#include "scatter_item.h"
#include "scene/3d/mesh_instance.h"
#include "scene/3d/visual_instance.h"
#include "scene/3d/physics_body.h"
#include "scene/3d/collision_shape.h"
#include "scene/3d/multimesh_instance.h"
#include "scene/resources/multimesh.h"

void ScatterItem::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_enabled", "v"), &ScatterItem::set_enabled);
	ClassDB::bind_method(D_METHOD("is_enabled"), &ScatterItem::is_enabled);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "enabled"), "set_enabled", "is_enabled");

	ClassDB::bind_method(D_METHOD("set_scenes", "v"), &ScatterItem::set_scenes);
	ClassDB::bind_method(D_METHOD("get_scenes"), &ScatterItem::get_scenes);
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "scenes", PROPERTY_HINT_TYPE_STRING, "17/17:PackedScene"), "set_scenes", "get_scenes");

	ClassDB::bind_method(D_METHOD("set_meshes", "v"), &ScatterItem::set_meshes);
	ClassDB::bind_method(D_METHOD("get_meshes"), &ScatterItem::get_meshes);
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "meshes", PROPERTY_HINT_TYPE_STRING, "17/17:Mesh"), "set_meshes", "get_meshes");

	ClassDB::bind_method(D_METHOD("set_no_repeat_variants", "v"), &ScatterItem::set_no_repeat_variants);
	ClassDB::bind_method(D_METHOD("is_no_repeat_variants"), &ScatterItem::is_no_repeat_variants);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "no_repeat_variants"), "set_no_repeat_variants", "is_no_repeat_variants");

	ClassDB::bind_method(D_METHOD("set_use_multimesh", "v"), &ScatterItem::set_use_multimesh);
	ClassDB::bind_method(D_METHOD("is_use_multimesh"), &ScatterItem::is_use_multimesh);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "use_multimesh"), "set_use_multimesh", "is_use_multimesh");

	ClassDB::bind_method(D_METHOD("set_mesh_rotation_degrees", "v"), &ScatterItem::set_mesh_rotation_degrees);
	ClassDB::bind_method(D_METHOD("get_mesh_rotation_degrees"), &ScatterItem::get_mesh_rotation_degrees);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR3, "mesh_rotation_degrees"), "set_mesh_rotation_degrees", "get_mesh_rotation_degrees");

	ClassDB::bind_method(D_METHOD("set_mesh_scale", "v"), &ScatterItem::set_mesh_scale);
	ClassDB::bind_method(D_METHOD("get_mesh_scale"), &ScatterItem::get_mesh_scale);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR3, "mesh_scale"), "set_mesh_scale", "get_mesh_scale");

	ClassDB::bind_method(D_METHOD("set_add_collision", "v"), &ScatterItem::set_add_collision);
	ClassDB::bind_method(D_METHOD("is_add_collision"), &ScatterItem::is_add_collision);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "add_collision"), "set_add_collision", "is_add_collision");

	ClassDB::bind_method(D_METHOD("set_collision_shape", "v"), &ScatterItem::set_collision_shape);
	ClassDB::bind_method(D_METHOD("get_collision_shape"), &ScatterItem::get_collision_shape);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "collision_shape", PROPERTY_HINT_ENUM, "Cylinder,Box"), "set_collision_shape", "get_collision_shape");

	ClassDB::bind_method(D_METHOD("set_collision_height", "v"), &ScatterItem::set_collision_height);
	ClassDB::bind_method(D_METHOD("get_collision_height"), &ScatterItem::get_collision_height);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "collision_height"), "set_collision_height", "get_collision_height");

	ClassDB::bind_method(D_METHOD("set_collision_size_scale", "v"), &ScatterItem::set_collision_size_scale);
	ClassDB::bind_method(D_METHOD("get_collision_size_scale"), &ScatterItem::get_collision_size_scale);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "collision_size_scale"), "set_collision_size_scale", "get_collision_size_scale");

	ClassDB::bind_method(D_METHOD("set_material_override", "v"), &ScatterItem::set_material_override);
	ClassDB::bind_method(D_METHOD("get_material_override"), &ScatterItem::get_material_override);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "material_override", PROPERTY_HINT_RESOURCE_TYPE, "Material"), "set_material_override", "get_material_override");

	ClassDB::bind_method(D_METHOD("set_cast_shadows", "v"), &ScatterItem::set_cast_shadows);
	ClassDB::bind_method(D_METHOD("is_cast_shadows"), &ScatterItem::is_cast_shadows);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "cast_shadows"), "set_cast_shadows", "is_cast_shadows");

	ClassDB::bind_method(D_METHOD("set_draw_distance", "v"), &ScatterItem::set_draw_distance);
	ClassDB::bind_method(D_METHOD("get_draw_distance"), &ScatterItem::get_draw_distance);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "draw_distance"), "set_draw_distance", "get_draw_distance");

	ClassDB::bind_method(D_METHOD("set_distribution", "v"), &ScatterItem::set_distribution);
	ClassDB::bind_method(D_METHOD("get_distribution"), &ScatterItem::get_distribution);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "distribution", PROPERTY_HINT_ENUM, "Random,GridJitter,Clusters"), "set_distribution", "get_distribution");

	ClassDB::bind_method(D_METHOD("set_count", "v"), &ScatterItem::set_count);
	ClassDB::bind_method(D_METHOD("get_count"), &ScatterItem::get_count);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "count"), "set_count", "get_count");

	ClassDB::bind_method(D_METHOD("set_search_effort", "v"), &ScatterItem::set_search_effort);
	ClassDB::bind_method(D_METHOD("get_search_effort"), &ScatterItem::get_search_effort);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "search_effort"), "set_search_effort", "get_search_effort");

	ClassDB::bind_method(D_METHOD("set_grid_spacing", "v"), &ScatterItem::set_grid_spacing);
	ClassDB::bind_method(D_METHOD("get_grid_spacing"), &ScatterItem::get_grid_spacing);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "grid_spacing"), "set_grid_spacing", "get_grid_spacing");

	ClassDB::bind_method(D_METHOD("set_grid_jitter", "v"), &ScatterItem::set_grid_jitter);
	ClassDB::bind_method(D_METHOD("get_grid_jitter"), &ScatterItem::get_grid_jitter);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "grid_jitter"), "set_grid_jitter", "get_grid_jitter");

	ClassDB::bind_method(D_METHOD("set_cluster_count", "v"), &ScatterItem::set_cluster_count);
	ClassDB::bind_method(D_METHOD("get_cluster_count"), &ScatterItem::get_cluster_count);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "cluster_count"), "set_cluster_count", "get_cluster_count");

	ClassDB::bind_method(D_METHOD("set_cluster_radius", "v"), &ScatterItem::set_cluster_radius);
	ClassDB::bind_method(D_METHOD("get_cluster_radius"), &ScatterItem::get_cluster_radius);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "cluster_radius"), "set_cluster_radius", "get_cluster_radius");

	ClassDB::bind_method(D_METHOD("set_footprint_radius", "v"), &ScatterItem::set_footprint_radius);
	ClassDB::bind_method(D_METHOD("get_footprint_radius"), &ScatterItem::get_footprint_radius);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "footprint_radius"), "set_footprint_radius", "get_footprint_radius");

	ClassDB::bind_method(D_METHOD("set_extra_spacing", "v"), &ScatterItem::set_extra_spacing);
	ClassDB::bind_method(D_METHOD("get_extra_spacing"), &ScatterItem::get_extra_spacing);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "extra_spacing"), "set_extra_spacing", "get_extra_spacing");

	ClassDB::bind_method(D_METHOD("set_avoid_other_items", "v"), &ScatterItem::set_avoid_other_items);
	ClassDB::bind_method(D_METHOD("is_avoid_other_items"), &ScatterItem::is_avoid_other_items);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "avoid_other_items"), "set_avoid_other_items", "is_avoid_other_items");

	ClassDB::bind_method(D_METHOD("set_scale_min", "v"), &ScatterItem::set_scale_min);
	ClassDB::bind_method(D_METHOD("get_scale_min"), &ScatterItem::get_scale_min);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "scale_min"), "set_scale_min", "get_scale_min");

	ClassDB::bind_method(D_METHOD("set_scale_max", "v"), &ScatterItem::set_scale_max);
	ClassDB::bind_method(D_METHOD("get_scale_max"), &ScatterItem::get_scale_max);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "scale_max"), "set_scale_max", "get_scale_max");

	ClassDB::bind_method(D_METHOD("set_y_stretch", "v"), &ScatterItem::set_y_stretch);
	ClassDB::bind_method(D_METHOD("get_y_stretch"), &ScatterItem::get_y_stretch);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "y_stretch"), "set_y_stretch", "get_y_stretch");

	ClassDB::bind_method(D_METHOD("set_random_yaw", "v"), &ScatterItem::set_random_yaw);
	ClassDB::bind_method(D_METHOD("is_random_yaw"), &ScatterItem::is_random_yaw);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "random_yaw"), "set_random_yaw", "is_random_yaw");

	ClassDB::bind_method(D_METHOD("set_align_to_normal", "v"), &ScatterItem::set_align_to_normal);
	ClassDB::bind_method(D_METHOD("get_align_to_normal"), &ScatterItem::get_align_to_normal);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "align_to_normal"), "set_align_to_normal", "get_align_to_normal");

	ClassDB::bind_method(D_METHOD("set_random_tilt_deg", "v"), &ScatterItem::set_random_tilt_deg);
	ClassDB::bind_method(D_METHOD("get_random_tilt_deg"), &ScatterItem::get_random_tilt_deg);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "random_tilt_deg"), "set_random_tilt_deg", "get_random_tilt_deg");

	ClassDB::bind_method(D_METHOD("set_snap_bottom_to_surface", "v"), &ScatterItem::set_snap_bottom_to_surface);
	ClassDB::bind_method(D_METHOD("is_snap_bottom_to_surface"), &ScatterItem::is_snap_bottom_to_surface);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "snap_bottom_to_surface"), "set_snap_bottom_to_surface", "is_snap_bottom_to_surface");

	ClassDB::bind_method(D_METHOD("set_y_offset", "v"), &ScatterItem::set_y_offset);
	ClassDB::bind_method(D_METHOD("get_y_offset"), &ScatterItem::get_y_offset);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "y_offset"), "set_y_offset", "get_y_offset");

	ClassDB::bind_method(D_METHOD("set_surface_name", "v"), &ScatterItem::set_surface_name);
	ClassDB::bind_method(D_METHOD("get_surface_name"), &ScatterItem::get_surface_name);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "surface_name"), "set_surface_name", "get_surface_name");

	ClassDB::bind_method(D_METHOD("set_max_slope_deg", "v"), &ScatterItem::set_max_slope_deg);
	ClassDB::bind_method(D_METHOD("get_max_slope_deg"), &ScatterItem::get_max_slope_deg);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "max_slope_deg"), "set_max_slope_deg", "get_max_slope_deg");

	ClassDB::bind_method(D_METHOD("set_min_height", "v"), &ScatterItem::set_min_height);
	ClassDB::bind_method(D_METHOD("get_min_height"), &ScatterItem::get_min_height);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "min_height"), "set_min_height", "get_min_height");

	ClassDB::bind_method(D_METHOD("set_max_height", "v"), &ScatterItem::set_max_height);
	ClassDB::bind_method(D_METHOD("get_max_height"), &ScatterItem::get_max_height);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "max_height"), "set_max_height", "get_max_height");

	ClassDB::bind_method(D_METHOD("set_use_noise", "v"), &ScatterItem::set_use_noise);
	ClassDB::bind_method(D_METHOD("is_use_noise"), &ScatterItem::is_use_noise);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "use_noise"), "set_use_noise", "is_use_noise");

	ClassDB::bind_method(D_METHOD("set_noise_period", "v"), &ScatterItem::set_noise_period);
	ClassDB::bind_method(D_METHOD("get_noise_period"), &ScatterItem::get_noise_period);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "noise_period"), "set_noise_period", "get_noise_period");

	ClassDB::bind_method(D_METHOD("set_noise_threshold", "v"), &ScatterItem::set_noise_threshold);
	ClassDB::bind_method(D_METHOD("get_noise_threshold"), &ScatterItem::get_noise_threshold);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "noise_threshold"), "set_noise_threshold", "get_noise_threshold");

	ClassDB::bind_method(D_METHOD("set_noise_seed_offset", "v"), &ScatterItem::set_noise_seed_offset);
	ClassDB::bind_method(D_METHOD("get_noise_seed_offset"), &ScatterItem::get_noise_seed_offset);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "noise_seed_offset"), "set_noise_seed_offset", "get_noise_seed_offset");

	ClassDB::bind_method(D_METHOD("set_use_density_mask", "v"), &ScatterItem::set_use_density_mask);
	ClassDB::bind_method(D_METHOD("is_use_density_mask"), &ScatterItem::is_use_density_mask);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "use_density_mask"), "set_use_density_mask", "is_use_density_mask");
}

void ScatterItem::prepare(int base_seed) {
	if (use_noise) {
		_noise = Ref<OpenSimplexNoise>(memnew(OpenSimplexNoise()));
		_noise->set_seed(base_seed + noise_seed_offset);
		_noise->set_period(MAX(noise_period, 0.1));
		_noise->set_octaves(2);
	} else {
		_noise = Ref<OpenSimplexNoise>();
	}
}

bool ScatterItem::passes_noise(const Vector3 &world_pos) const {
	if (_noise.is_null()) return true;
	return _noise->get_noise_2d(world_pos.x, world_pos.z) > noise_threshold;
}

String ScatterItem::get_configuration_warning() const {
	if (scenes.empty() && meshes.empty()) {
		return "Add a scene (.tscn) in 'scenes' or a Mesh in 'meshes'.";
	}
	return "";
}

Transform ScatterItem::mesh_base_transform() const {
	Basis rot(Vector3(
		Math::deg2rad(mesh_rotation_degrees.x),
		Math::deg2rad(mesh_rotation_degrees.y),
		Math::deg2rad(mesh_rotation_degrees.z)));
	Basis sc(Vector3(mesh_scale.x, 0, 0), Vector3(0, mesh_scale.y, 0), Vector3(0, 0, mesh_scale.z));
	return Transform(rot * sc, Vector3());
}

static void _collect_aabb_rec(Node *node, Transform parent_xf, bool is_root, AABB &out_box, bool &has_box, int &verts) {
	Transform xf = parent_xf;
	if (!is_root) {
		Spatial *sp = Object::cast_to<Spatial>(node);
		if (sp) xf = parent_xf * sp->get_transform();
	}
	MeshInstance *mi = Object::cast_to<MeshInstance>(node);
	if (mi && mi->get_mesh().is_valid()) {
		Ref<Mesh> m = mi->get_mesh();
		for (int i = 0; i < m->get_surface_count(); i++) verts += m->surface_get_array_len(i);
		AABB b = xf.xform(m->get_aabb());
		if (has_box) out_box = out_box.merge(b);
		else { out_box = b; has_box = true; }
	}
	for (int i = 0; i < node->get_child_count(); i++) {
		_collect_aabb_rec(node->get_child(i), xf, false, out_box, has_box, verts);
	}
}

static Dictionary _base_slice_for(const Ref<Mesh> &m, const Transform &base, real_t collision_height, real_t collision_size_scale) {
	Dictionary d;
	PoolVector<Face3> faces = m->get_faces(); // triangles: 3 points each
	Vector<Vector3> pts;
	real_t min_y = 1e6, max_y = -1e6;
	for (int i = 0; i < faces.size(); i++) {
		Face3 f = faces[i];
		for (int j = 0; j < 3; j++) {
			Vector3 p = base.xform(f.vertex[j]);
			pts.push_back(p);
			min_y = MIN(min_y, p.y);
			max_y = MAX(max_y, p.y);
		}
	}
	if (pts.empty()) {
		AABB bb = base.xform(m->get_aabb());
		real_t hh = MAX(MIN(collision_height, bb.size.y), 0.05);
		d["center"] = Vector3(bb.position.x + bb.size.x * 0.5, bb.position.y + hh * 0.5, bb.position.z + bb.size.z * 0.5);
		d["half"] = Vector2(MAX(bb.size.x * 0.5 * collision_size_scale, 0.05), MAX(bb.size.z * 0.5 * collision_size_scale, 0.05));
		d["height"] = hh;
		return d;
	}
	real_t h = MAX(MIN(collision_height, max_y - min_y), 0.05);
	real_t limit = min_y + h;
	real_t min_x = 1e6, max_x = -1e6, min_z = 1e6, max_z = -1e6;
	for (int i = 0; i < pts.size(); i++) {
		const Vector3 &p = pts[i];
		if (p.y <= limit + 0.0001) {
			min_x = MIN(min_x, p.x); max_x = MAX(max_x, p.x);
			min_z = MIN(min_z, p.z); max_z = MAX(max_z, p.z);
		}
	}
	d["center"] = Vector3((min_x + max_x) * 0.5, min_y + h * 0.5, (min_z + max_z) * 0.5);
	d["half"] = Vector2(MAX((max_x - min_x) * 0.5 * collision_size_scale, 0.05), MAX((max_z - min_z) * 0.5 * collision_size_scale, 0.05));
	d["height"] = h;
	return d;
}

Vector<ScatterItem::VariantData> ScatterItem::build_variants() {
	Vector<VariantData> out;

	for (int i = 0; i < scenes.size(); i++) {
		Ref<PackedScene> sc = scenes[i];
		if (sc.is_null()) continue;
		Node *inst = sc->instance();
		if (!inst) continue;
		if (!Object::cast_to<Spatial>(inst)) {
			WARN_PRINT("ScatterItem: scene root must be Spatial.");
			memdelete(inst);
			continue;
		}
		AABB box;
		bool has_box = false;
		int verts = 0;
		_collect_aabb_rec(inst, Transform(), true, box, has_box, verts);
		memdelete(inst);

		VariantData v;
		v.scene = sc;
		v.aabb = box;
		v.verts = verts;
		out.push_back(v);
	}

	for (int i = 0; i < meshes.size(); i++) {
		Ref<Mesh> m = meshes[i];
		if (m.is_null()) continue;
		int verts = 0;
		for (int s = 0; s < m->get_surface_count(); s++) verts += m->surface_get_array_len(s);

		VariantData v;
		v.mesh = m;
		v.verts = verts;
		Transform base = mesh_base_transform();
		v.aabb = base.xform(m->get_aabb());
		if (add_collision) {
			Dictionary d = _base_slice_for(m, base, collision_height, collision_size_scale);
			v.has_col = true;
			v.col_center = d["center"];
			v.col_half = d["half"];
			v.col_height = d["height"];
			v.col_cylinder = (collision_shape == CYLINDER);
		}
		out.push_back(v);
	}
	return out;
}

Ref<Shape> ScatterItem::make_collision_shape(const VariantData &v) const {
	if (!v.has_col) return Ref<Shape>();
	if (collision_shape == BOX) {
		Ref<BoxShape> b = memnew(BoxShape());
		b->set_extents(Vector3(v.col_half.x, v.col_height * 0.5, v.col_half.y));
		return b;
	}
	Ref<CylinderShape> c = memnew(CylinderShape());
	c->set_radius(MAX(v.col_half.x, v.col_half.y));
	c->set_height(v.col_height);
	return c;
}

void ScatterItem::apply_settings(Node *node) {
	if (!node) return;
	GeometryInstance *g = Object::cast_to<GeometryInstance>(node);
	if (g) {
		if (material_override.is_valid()) g->set_material_override(material_override);
		g->set_cast_shadows_setting(cast_shadows ? GeometryInstance::SHADOW_CASTING_SETTING_ON : GeometryInstance::SHADOW_CASTING_SETTING_OFF);
		// lod_max_distance not on MultiMeshInstance in 3.x; apply only if property exists via _set
		if (draw_distance > 0.0) {
			node->set("lod_max_distance", draw_distance);
		}
	}
	for (int i = 0; i < node->get_child_count(); i++) {
		apply_settings(node->get_child(i));
	}
}

ScatterItem::ScatterItem() {
	enabled = true;
	no_repeat_variants = false;
	use_multimesh = false;
	mesh_rotation_degrees = Vector3(0, 0, 0);
	mesh_scale = Vector3(1, 1, 1);
	add_collision = false;
	collision_shape = CYLINDER;
	collision_height = 1.0;
	collision_size_scale = 1.0;
	cast_shadows = false;
	draw_distance = 60.0;
	distribution = RANDOM;
	count = 500;
	search_effort = 30;
	grid_spacing = 6.0;
	grid_jitter = 0.8;
	cluster_count = 10;
	cluster_radius = 12.0;
	footprint_radius = 1.0;
	extra_spacing = 0.0;
	avoid_other_items = true;
	scale_min = 0.8;
	scale_max = 1.3;
	y_stretch = Vector2(1.0, 1.0);
	random_yaw = true;
	align_to_normal = 0.0;
	random_tilt_deg = 0.0;
	snap_bottom_to_surface = true;
	y_offset = 0.0;
	surface_name = "";
	max_slope_deg = 40.0;
	min_height = -10000.0;
	max_height = 10000.0;
	use_noise = false;
	noise_period = 40.0;
	noise_threshold = 0.0;
	noise_seed_offset = 0;
	use_density_mask = true;
}