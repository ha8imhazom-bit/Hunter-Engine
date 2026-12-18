#include "planar_shadow.h"

#include "core/engine.h"
#include "core/math/convex_hull.h"
#include "core/math/math_funcs.h"
#include "scene/3d/collision_object.h"
#include "scene/3d/light.h"
#include "scene/main/scene_tree.h"
#include "scene/resources/world.h"

Ref<Shader> PlanarShadow::_shared_shader;

// The shadow is projected in the vertex shader: every point of the simplified shape is moved along
// the light direction until it touches the ground plane. Only the faces that look at the light are
// drawn, so one object never darkens itself twice.
static const char *PLANAR_SHADOW_SHADER = R"SHADER(
shader_type spatial;
render_mode skip_vertex_transform, unshaded, cull_disabled, depth_draw_never, blend_mix;

uniform vec4 shadow_color : hint_color = vec4(0.0, 0.0, 0.0, 0.4);
uniform vec3 plane_point = vec3(0.0, 0.0, 0.0);
uniform vec3 plane_normal = vec3(0.0, 1.0, 0.0);
uniform vec3 light_dir = vec3(0.0, -1.0, 0.0);
uniform vec3 center_local = vec3(0.0, 0.0, 0.0);
uniform float alpha_mul = 1.0;
uniform float shrink = 1.0;
uniform float max_len = 1000.0;
uniform float lift = 0.02;

varying float lit;

vec3 project_point(vec3 wp) {
	float denom = dot(plane_normal, light_dir);
	float t = dot(plane_normal, plane_point - wp) / denom;
	vec3 off = light_dir * t;
	float up = dot(off, plane_normal);
	vec3 horiz = off - plane_normal * up;
	float hl = length(horiz);
	if (hl > max_len) {
		off = plane_normal * up + horiz * (max_len / hl);
	}
	return wp + off;
}

void vertex() {
	vec3 wp = (WORLD_MATRIX * vec4(VERTEX, 1.0)).xyz;
	vec3 wn = normalize((WORLD_MATRIX * vec4(NORMAL, 0.0)).xyz);
	lit = dot(wn, -light_dir);
	vec3 pc = project_point((WORLD_MATRIX * vec4(center_local, 1.0)).xyz);
	vec3 pp = project_point(wp);
	pp = pc + (pp - pc) * shrink;
	pp += plane_normal * lift;
	VERTEX = (INV_CAMERA_MATRIX * vec4(pp, 1.0)).xyz;
}

void fragment() {
	if (lit <= 0.0) {
		discard;
	}
	ALBEDO = shadow_color.rgb;
	ALPHA = shadow_color.a * alpha_mul;
}
)SHADER";

#define PSH_BIND(m_name)                                                                      \
	ClassDB::bind_method(D_METHOD("set_" #m_name, "value"), &PlanarShadow::set_##m_name); \
	ClassDB::bind_method(D_METHOD("get_" #m_name), &PlanarShadow::get_##m_name);
#define PSH_BIND_BOOL(m_name)                                                                 \
	ClassDB::bind_method(D_METHOD("set_" #m_name, "value"), &PlanarShadow::set_##m_name); \
	ClassDB::bind_method(D_METHOD("is_" #m_name), &PlanarShadow::is_##m_name);

PlanarShadow::PlanarShadow() {
	shape_mode = SHAPE_HULL;
	shadow_color = Color(0, 0, 0, 0.4);
	y_offset = 0.02;

	light_mode = LIGHT_DOWN;
	light_direction = Vector3(0.3, -1.0, 0.2);
	hide_without_light = true;
	min_light_angle_deg = 15.0;
	light_smooth_speed = 6.0;
	max_length = 12.0;

	ground_mask = 1;
	ray_up = 0.5;
	ray_down = 30.0;
	update_interval = 0.05;
	ground_smooth_speed = 15.0;

	fade_start_height = 0.3;
	fade_end_height = 4.0;
	min_scale = 0.6;
	fade_speed = 10.0;

	wall_clamp = true;
	wall_mask = 1;
	wall_margin = 0.1;

	_mi = nullptr;
	_light_init = false;
	_timer = 0.0;
	_has_ground = false;
	_ground_init = false;
	_wall_len_t = 1000.0;
	_wall_len_cur = 1000.0;
	_alpha = 0.0;
	_ground_n_t = Vector3(0, 1, 0);
	_ground_n = Vector3(0, 1, 0);
	_light_cur = Vector3(0, -1, 0);
}

void PlanarShadow::cleanup_shader() {
	_shared_shader.unref();
}

// =====================================================================
// Building the simple shape
Node *PlanarShadow::_get_target_node() const {
	if (target.is_empty()) {
		return get_parent();
	}
	return get_node_or_null(target);
}

void PlanarShadow::_add_mesh_points(MeshInstance *p_mi, const Transform &p_to_local, Vector<Vector3> &r_pts) const {
	Ref<Mesh> m = p_mi->get_mesh();
	if (m.is_null()) {
		return;
	}
	Transform xf = p_to_local * p_mi->get_global_transform();
	for (int s = 0; s < m->get_surface_count(); s++) {
		Array a = m->surface_get_arrays(s);
		if (a.size() <= Mesh::ARRAY_VERTEX) {
			continue;
		}
		PoolVector<Vector3> v = a[Mesh::ARRAY_VERTEX];
		int n = v.size();
		PoolVector<Vector3>::Read r = v.read();
		for (int i = 0; i < n; i++) {
			r_pts.push_back(xf.xform(r[i]));
		}
	}
}

void PlanarShadow::_collect_points(Node *p_node, const Transform &p_to_local, bool p_is_root, Vector<Vector3> &r_pts) const {
	if (p_node == this || p_node == _mi) {
		return; // never include ourselves or our own shadow mesh
	}
	MeshInstance *mi = Object::cast_to<MeshInstance>(p_node);
	if (mi) {
		_add_mesh_points(mi, p_to_local, r_pts);
	}
	for (int i = 0; i < p_node->get_child_count(); i++) {
		_collect_points(p_node->get_child(i), p_to_local, false, r_pts);
	}
}

void PlanarShadow::_commit_mesh(const PoolVector<Vector3> &p_v, const PoolVector<Vector3> &p_n) {
	Array arrays;
	arrays.resize(VS::ARRAY_MAX);
	arrays[VS::ARRAY_VERTEX] = p_v;
	arrays[VS::ARRAY_NORMAL] = p_n;
	_mesh.instance();
	_mesh->add_surface_from_arrays(Mesh::PRIMITIVE_TRIANGLES, arrays);
}

bool PlanarShadow::_build_hull_mesh(const Vector<Vector3> &p_pts) {
	if (p_pts.size() < 4) {
		return false;
	}
	Geometry::MeshData md;
	if (ConvexHullComputer::convex_hull(p_pts, md) != OK || md.faces.empty()) {
		return false;
	}
	PoolVector<Vector3> verts;
	PoolVector<Vector3> norms;
	for (int f = 0; f < md.faces.size(); f++) {
		const Vector<int> &idx = md.faces[f].indices;
		Vector3 nrm = md.faces[f].plane.normal;
		for (int i = 1; i + 1 < idx.size(); i++) { // triangle fan
			verts.push_back(md.vertices[idx[0]]);
			verts.push_back(md.vertices[idx[i]]);
			verts.push_back(md.vertices[idx[i + 1]]);
			norms.push_back(nrm);
			norms.push_back(nrm);
			norms.push_back(nrm);
		}
	}
	if (verts.size() < 3) {
		return false;
	}
	_commit_mesh(verts, norms);
	return true;
}

void PlanarShadow::_build_box_mesh(const AABB &p_box) {
	Vector3 h = p_box.size * 0.5;
	Vector3 c = p_box.position + h;
	PoolVector<Vector3> verts;
	PoolVector<Vector3> norms;
	for (int axis = 0; axis < 3; axis++) {
		for (int sgn = -1; sgn <= 1; sgn += 2) {
			Vector3 n;
			n[axis] = sgn;
			int a1 = (axis + 1) % 3;
			int a2 = (axis + 2) % 3;
			Vector3 u;
			u[a1] = h[a1];
			Vector3 v;
			v[a2] = h[a2];
			Vector3 fc = c + Vector3(n.x * h.x, n.y * h.y, n.z * h.z);
			Vector3 q0 = fc - u - v;
			Vector3 q1 = fc + u - v;
			Vector3 q2 = fc + u + v;
			Vector3 q3 = fc - u + v;
			Vector3 tri[6] = { q0, q1, q2, q0, q2, q3 };
			for (int i = 0; i < 6; i++) {
				verts.push_back(tri[i]);
				norms.push_back(n);
			}
		}
	}
	_commit_mesh(verts, norms);
}

void PlanarShadow::rebuild() {
	if (!is_inside_tree() || _mi == nullptr) {
		return;
	}
	Vector<Vector3> pts;
	Transform to_local = get_global_transform().affine_inverse();
	if (shape_mode == SHAPE_PROXY) {
		for (int i = 0; i < get_child_count(); i++) {
			_collect_points(get_child(i), to_local, true, pts);
		}
	} else {
		Node *root = _get_target_node();
		if (root) {
			_collect_points(root, to_local, true, pts);
		}
	}

	_mesh.unref();
	if (pts.empty()) {
		WARN_PRINT(String::utf8("PlanarShadow: مش لاقي ميشات أعمل منها ظل. حط النود كابن لـ MeshInstance (أو اختار target)."));
		_mi->set_mesh(Ref<Mesh>());
		_mi->set_visible(false);
		return;
	}

	AABB box(pts[0], Vector3());
	for (int i = 1; i < pts.size(); i++) {
		box.expand_to(pts[i]);
	}
	_aabb_local = box;
	_center_local = box.position + box.size * 0.5;

	bool ok = false;
	if (shape_mode != SHAPE_BOX) {
		ok = _build_hull_mesh(pts);
	}
	if (!ok) {
		_build_box_mesh(box);
	}

	_mi->set_mesh(_mesh);
	_mi->set_extra_cull_margin(ray_down + max_length + 1.0); // the shadow is far from the object's own box

	_light_init = false;
	_ground_init = false;
	_has_ground = false;
	_alpha = 0.0;
	_timer = 0.0;
	_mi->set_visible(false);
	_push_params(1.0);
}

void PlanarShadow::set_shape_mode(ShapeMode p_mode) {
	shape_mode = p_mode;
	rebuild();
}

// =====================================================================
// Light
Vector3 PlanarShadow::_target_light_dir(bool &r_light_on) const {
	r_light_on = true;
	Vector3 d(0, -1, 0);

	if (light_mode == LIGHT_FIXED) {
		if (light_direction.length_squared() > 0.0001f) {
			d = light_direction.normalized();
		}
	} else if (light_mode == LIGHT_NODE) {
		Spatial *l = nullptr;
		if (!light_node.is_empty()) {
			l = Object::cast_to<Spatial>(get_node_or_null(light_node));
		}
		if (l) {
			d = -l->get_global_transform().basis.get_axis(2).normalized();
			if (!l->is_visible_in_tree()) {
				r_light_on = false;
			}
			Light *lt = Object::cast_to<Light>(l);
			if (lt && lt->get_param(Light::PARAM_ENERGY) <= 0.0f) {
				r_light_on = false;
			}
		} else if (hide_without_light) {
			r_light_on = false;
		}
	}

	// a light that is almost horizontal would make shadows infinitely long
	float s = Math::sin(Math::deg2rad(CLAMP(min_light_angle_deg, 1.0f, 85.0f)));
	if (-d.y < s) {
		Vector3 h(d.x, 0, d.z);
		float hl = h.length();
		if (hl < 0.0001f) {
			d = Vector3(0, -1, 0);
		} else {
			float c = Math::sqrt(MAX(1.0f - s * s, 0.0f));
			d = (h / hl) * c + Vector3(0, -s, 0);
		}
	}
	return d;
}

// =====================================================================
// Ground and walls
static void _psh_add_body_ancestors(Node *p_node, Set<RID> &r_exclude) {
	Node *n = p_node;
	while (n) {
		CollisionObject *co = Object::cast_to<CollisionObject>(n);
		if (co) {
			r_exclude.insert(co->get_rid());
		}
		n = n->get_parent();
	}
}

void PlanarShadow::_cast_rays(const Vector3 &p_center, float p_bottom_y, float p_top_y, float p_radius, const Transform &p_gx) {
	Ref<World> world = get_world();
	if (world.is_null()) {
		return;
	}
	PhysicsDirectSpaceState *space = world->get_direct_space_state();
	if (space == nullptr) {
		return;
	}

	Set<RID> exclude;
	_psh_add_body_ancestors(this, exclude); // the object's own body must not count as ground or wall
	Node *tn = _get_target_node();
	if (tn) {
		_psh_add_body_ancestors(tn, exclude);
	}

	// ground
	Vector3 from(p_center.x, p_bottom_y + ray_up, p_center.z);
	Vector3 to(p_center.x, p_bottom_y - ray_down, p_center.z);
	PhysicsDirectSpaceState::RayResult r;
	if (space->intersect_ray(from, to, r, exclude, ground_mask)) {
		Vector3 n = r.normal;
		if (n.y < 0.0f) {
			n = -n;
		}
		_ground_pt_t = r.position;
		_ground_n_t = n.normalized();
		_has_ground = true;
	} else {
		_has_ground = false;
	}

	// wall in the direction the shadow is going to fall
	_wall_len_t = max_length;
	if (wall_clamp && _has_ground) {
		Vector3 hd(_light_cur.x, 0, _light_cur.z);
		float hl = hd.length();
		if (hl > 0.01f) {
			hd /= hl;
			float obj_h = MAX(p_top_y - _ground_pt_t.y, 0.0f);
			float down = MAX(-_light_cur.y, 0.01f);
			float expected = obj_h * hl / down;
			float len = MIN(expected, max_length) + p_radius + wall_margin + 0.5f;
			Vector3 start(p_center.x, _ground_pt_t.y + 0.2f, p_center.z);
			PhysicsDirectSpaceState::RayResult wr;
			if (space->intersect_ray(start, start + hd * len, wr, exclude, wall_mask)) {
				float d = (wr.position - start).length();
				_wall_len_t = MAX(d - p_radius - wall_margin, 0.0f);
			}
		}
	}
}

// =====================================================================
void PlanarShadow::_push_params(float p_shrink) {
	if (_material.is_null()) {
		return;
	}
	_material->set_shader_param("shadow_color", shadow_color);
	_material->set_shader_param("plane_point", _ground_pt);
	_material->set_shader_param("plane_normal", _ground_n);
	_material->set_shader_param("light_dir", _light_cur);
	_material->set_shader_param("center_local", _center_local);
	_material->set_shader_param("alpha_mul", _alpha);
	_material->set_shader_param("shrink", p_shrink);
	_material->set_shader_param("max_len", MIN(max_length, _wall_len_cur));
	_material->set_shader_param("lift", y_offset);
}

void PlanarShadow::_update(float p_delta) {
	if (_mi == nullptr || _mesh.is_null() || !is_inside_tree()) {
		return;
	}
	Transform gx = get_global_transform();

	// light
	bool light_on = true;
	Vector3 td = _target_light_dir(light_on);
	if (!_light_init) {
		_light_cur = td;
		_light_init = true;
	} else {
		float k = MIN(1.0f, p_delta * MAX(light_smooth_speed, 0.01f));
		_light_cur = _light_cur.linear_interpolate(td, k);
		if (_light_cur.length_squared() < 0.0001f) {
			_light_cur = td;
		}
		_light_cur.normalize();
	}

	// the object's box in the world
	float bottom_y = 1e20;
	float top_y = -1e20;
	for (int i = 0; i < 8; i++) {
		Vector3 corner = _aabb_local.position + _aabb_local.size * Vector3((float)(i & 1), (float)((i >> 1) & 1), (float)((i >> 2) & 1));
		float y = gx.xform(corner).y;
		bottom_y = MIN(bottom_y, y);
		top_y = MAX(top_y, y);
	}
	Vector3 center = gx.xform(_center_local);
	Vector3 e = _aabb_local.size * 0.5;
	Vector3 sc = gx.basis.get_scale();
	float radius = Math::sqrt(e.x * e.x * sc.x * sc.x + e.z * e.z * sc.z * sc.z);

	// rays (only every update_interval seconds)
	_timer -= p_delta;
	if (_timer <= 0.0f) {
		_timer = MAX(update_interval, 0.01f);
		_cast_rays(center, bottom_y, top_y, radius, gx);
		if (_has_ground && !_ground_init) {
			_ground_pt = _ground_pt_t;
			_ground_n = _ground_n_t;
			_wall_len_cur = _wall_len_t;
			_ground_init = true;
			_alpha = 0.0; // fades in from the first frame it has ground
		}
	}

	if (!_ground_init) {
		_mi->set_visible(false);
		return;
	}

	if (_has_ground) {
		float kg = MIN(1.0f, p_delta * MAX(ground_smooth_speed, 0.01f));
		_ground_pt = _ground_pt.linear_interpolate(_ground_pt_t, kg);
		_ground_n = _ground_n.linear_interpolate(_ground_n_t, kg).normalized();
		_wall_len_cur += (_wall_len_t - _wall_len_cur) * kg;
	}

	// fade and shrink with height
	float height = MAX(bottom_y - _ground_pt.y, 0.0f);
	float t = CLAMP((height - fade_start_height) / MAX(fade_end_height - fade_start_height, 0.01f), 0.0f, 1.0f);
	float alpha_target = (_has_ground && light_on) ? (1.0f - t) : 0.0f;
	_alpha += (alpha_target - _alpha) * MIN(1.0f, p_delta * MAX(fade_speed, 0.01f));
	float shrink = Math::lerp(1.0f, CLAMP(min_scale, 0.0f, 1.0f), t);

	_mi->set_visible(_alpha > 0.01f);
	_push_params(shrink);
}

// =====================================================================
void PlanarShadow::_notification(int p_what) {
	switch (p_what) {
		case NOTIFICATION_READY: {
			if (_mi == nullptr) {
				_mi = memnew(MeshInstance);
				_mi->set_name("_shadow");
				_mi->set_cast_shadows_setting(GeometryInstance::SHADOW_CASTING_SETTING_OFF);
				_mi->set_visible(false);
				add_child(_mi);

				if (_shared_shader.is_null()) {
					_shared_shader.instance();
					_shared_shader->set_code(PLANAR_SHADOW_SHADER);
				}
				_material.instance();
				_material->set_shader(_shared_shader);
				_mi->set_material_override(_material);
			}
			rebuild();
			set_physics_process_internal(true);

			// the proxy shapes are only needed as data: hide them in the game (they stay visible in the editor)
			if (shape_mode == SHAPE_PROXY && !Engine::get_singleton()->is_editor_hint()) {
				for (int i = 0; i < get_child_count(); i++) {
					MeshInstance *pm = Object::cast_to<MeshInstance>(get_child(i));
					if (pm && pm != _mi) {
						pm->set_visible(false);
					}
				}
			}
		} break;
		case NOTIFICATION_INTERNAL_PHYSICS_PROCESS: {
			_update(get_physics_process_delta_time());
		} break;
	}
}

void PlanarShadow::_bind_methods() {
	ClassDB::bind_method(D_METHOD("rebuild"), &PlanarShadow::rebuild);
	ClassDB::bind_method(D_METHOD("set_shape_mode", "value"), &PlanarShadow::set_shape_mode);
	ClassDB::bind_method(D_METHOD("get_shape_mode"), &PlanarShadow::get_shape_mode);

	PSH_BIND(target)
	PSH_BIND(shadow_color)
	PSH_BIND(y_offset)
	PSH_BIND(light_mode)
	PSH_BIND(light_direction)
	PSH_BIND(light_node)
	PSH_BIND_BOOL(hide_without_light)
	PSH_BIND(min_light_angle_deg)
	PSH_BIND(light_smooth_speed)
	PSH_BIND(max_length)
	PSH_BIND(ground_mask)
	PSH_BIND(ray_up)
	PSH_BIND(ray_down)
	PSH_BIND(update_interval)
	PSH_BIND(ground_smooth_speed)
	PSH_BIND(fade_start_height)
	PSH_BIND(fade_end_height)
	PSH_BIND(min_scale)
	PSH_BIND(fade_speed)
	PSH_BIND_BOOL(wall_clamp)
	PSH_BIND(wall_mask)
	PSH_BIND(wall_margin)

	ADD_GROUP("Target", "");
	ADD_PROPERTY(PropertyInfo(Variant::NODE_PATH, "target", PROPERTY_HINT_NODE_PATH_VALID_TYPES, "Spatial"), "set_target", "get_target");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "shape_mode", PROPERTY_HINT_ENUM, "Hull,Box,Proxy"), "set_shape_mode", "get_shape_mode");

	ADD_GROUP("Look", "");
	ADD_PROPERTY(PropertyInfo(Variant::COLOR, "shadow_color"), "set_shadow_color", "get_shadow_color");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "y_offset", PROPERTY_HINT_RANGE, "0,1,0.001,or_greater"), "set_y_offset", "get_y_offset");

	ADD_GROUP("Light", "");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "light_mode", PROPERTY_HINT_ENUM, "Down,Fixed,Node"), "set_light_mode", "get_light_mode");
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR3, "light_direction"), "set_light_direction", "get_light_direction");
	ADD_PROPERTY(PropertyInfo(Variant::NODE_PATH, "light_node", PROPERTY_HINT_NODE_PATH_VALID_TYPES, "Spatial"), "set_light_node", "get_light_node");
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "hide_without_light"), "set_hide_without_light", "is_hide_without_light");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "min_light_angle_deg", PROPERTY_HINT_RANGE, "1,85,0.5"), "set_min_light_angle_deg", "get_min_light_angle_deg");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "light_smooth_speed", PROPERTY_HINT_RANGE, "0.1,50,0.1"), "set_light_smooth_speed", "get_light_smooth_speed");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "max_length", PROPERTY_HINT_RANGE, "0,100,0.1,or_greater"), "set_max_length", "get_max_length");

	ADD_GROUP("Ground", "");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "ground_mask", PROPERTY_HINT_LAYERS_3D_PHYSICS), "set_ground_mask", "get_ground_mask");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "ray_up", PROPERTY_HINT_RANGE, "0,10,0.01,or_greater"), "set_ray_up", "get_ray_up");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "ray_down", PROPERTY_HINT_RANGE, "0,200,0.1,or_greater"), "set_ray_down", "get_ray_down");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "update_interval", PROPERTY_HINT_RANGE, "0.01,1,0.01,or_greater"), "set_update_interval", "get_update_interval");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "ground_smooth_speed", PROPERTY_HINT_RANGE, "0.1,60,0.1"), "set_ground_smooth_speed", "get_ground_smooth_speed");

	ADD_GROUP("Height Fade", "");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "fade_start_height", PROPERTY_HINT_RANGE, "0,50,0.01,or_greater"), "set_fade_start_height", "get_fade_start_height");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "fade_end_height", PROPERTY_HINT_RANGE, "0,100,0.01,or_greater"), "set_fade_end_height", "get_fade_end_height");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "min_scale", PROPERTY_HINT_RANGE, "0,1,0.01"), "set_min_scale", "get_min_scale");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "fade_speed", PROPERTY_HINT_RANGE, "0.1,60,0.1"), "set_fade_speed", "get_fade_speed");

	ADD_GROUP("Walls", "");
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "wall_clamp"), "set_wall_clamp", "is_wall_clamp");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "wall_mask", PROPERTY_HINT_LAYERS_3D_PHYSICS), "set_wall_mask", "get_wall_mask");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "wall_margin", PROPERTY_HINT_RANGE, "0,5,0.01,or_greater"), "set_wall_margin", "get_wall_margin");

	BIND_ENUM_CONSTANT(SHAPE_HULL);
	BIND_ENUM_CONSTANT(SHAPE_BOX);
	BIND_ENUM_CONSTANT(SHAPE_PROXY);
	BIND_ENUM_CONSTANT(LIGHT_DOWN);
	BIND_ENUM_CONSTANT(LIGHT_FIXED);
	BIND_ENUM_CONSTANT(LIGHT_NODE);
}
