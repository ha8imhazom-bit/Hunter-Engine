#include "line_scatter_piece.h"
#include "core/math/face3.h"
#include "core/sort_array.h"
#include "scene/3d/mesh_instance.h"

void LineScatterPiece::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_enabled", "v"), &LineScatterPiece::set_enabled);
	ClassDB::bind_method(D_METHOD("is_enabled"), &LineScatterPiece::is_enabled);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "enabled"), "set_enabled", "is_enabled");

	ClassDB::bind_method(D_METHOD("set_scene", "v"), &LineScatterPiece::set_scene);
	ClassDB::bind_method(D_METHOD("get_scene"), &LineScatterPiece::get_scene);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "scene", PROPERTY_HINT_RESOURCE_TYPE, "PackedScene"), "set_scene", "get_scene");

	ClassDB::bind_method(D_METHOD("set_mesh", "v"), &LineScatterPiece::set_mesh);
	ClassDB::bind_method(D_METHOD("get_mesh"), &LineScatterPiece::get_mesh);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "mesh", PROPERTY_HINT_RESOURCE_TYPE, "Mesh"), "set_mesh", "get_mesh");

	ClassDB::bind_method(D_METHOD("set_material_override", "v"), &LineScatterPiece::set_material_override);
	ClassDB::bind_method(D_METHOD("get_material_override"), &LineScatterPiece::get_material_override);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "material_override", PROPERTY_HINT_RESOURCE_TYPE, "Material"), "set_material_override", "get_material_override");

	ClassDB::bind_method(D_METHOD("set_cast_shadows", "v"), &LineScatterPiece::set_cast_shadows);
	ClassDB::bind_method(D_METHOD("is_cast_shadows"), &LineScatterPiece::is_cast_shadows);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "cast_shadows"), "set_cast_shadows", "is_cast_shadows");

	ClassDB::bind_method(D_METHOD("set_draw_distance", "v"), &LineScatterPiece::set_draw_distance);
	ClassDB::bind_method(D_METHOD("get_draw_distance"), &LineScatterPiece::get_draw_distance);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "draw_distance"), "set_draw_distance", "get_draw_distance");

	ClassDB::bind_method(D_METHOD("set_is_start_piece", "v"), &LineScatterPiece::set_is_start_piece);
	ClassDB::bind_method(D_METHOD("get_is_start_piece"), &LineScatterPiece::get_is_start_piece);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "is_start_piece"), "set_is_start_piece", "get_is_start_piece");

	ClassDB::bind_method(D_METHOD("set_is_end_piece", "v"), &LineScatterPiece::set_is_end_piece);
	ClassDB::bind_method(D_METHOD("get_is_end_piece"), &LineScatterPiece::get_is_end_piece);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "is_end_piece"), "set_is_end_piece", "get_is_end_piece");

	ClassDB::bind_method(D_METHOD("set_weight", "v"), &LineScatterPiece::set_weight);
	ClassDB::bind_method(D_METHOD("get_weight"), &LineScatterPiece::get_weight);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "weight"), "set_weight", "get_weight");

	ClassDB::bind_method(D_METHOD("set_forward_axis", "v"), &LineScatterPiece::set_forward_axis);
	ClassDB::bind_method(D_METHOD("get_forward_axis"), &LineScatterPiece::get_forward_axis);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "forward_axis", PROPERTY_HINT_ENUM, "X,Z"), "set_forward_axis", "get_forward_axis");

	ClassDB::bind_method(D_METHOD("set_length", "v"), &LineScatterPiece::set_length);
	ClassDB::bind_method(D_METHOD("get_length"), &LineScatterPiece::get_length);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "length"), "set_length", "get_length");

	ClassDB::bind_method(D_METHOD("set_gap", "v"), &LineScatterPiece::set_gap);
	ClassDB::bind_method(D_METHOD("get_gap"), &LineScatterPiece::get_gap);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "gap"), "set_gap", "get_gap");

	ClassDB::bind_method(D_METHOD("set_include_collision_in_length", "v"), &LineScatterPiece::set_include_collision_in_length);
	ClassDB::bind_method(D_METHOD("is_include_collision_in_length"), &LineScatterPiece::is_include_collision_in_length);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "include_collision_in_length"), "set_include_collision_in_length", "is_include_collision_in_length");

	ClassDB::bind_method(D_METHOD("set_rotation_fix_degrees", "v"), &LineScatterPiece::set_rotation_fix_degrees);
	ClassDB::bind_method(D_METHOD("get_rotation_fix_degrees"), &LineScatterPiece::get_rotation_fix_degrees);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR3, "rotation_fix_degrees"), "set_rotation_fix_degrees", "get_rotation_fix_degrees");

	ClassDB::bind_method(D_METHOD("set_scale_fix", "v"), &LineScatterPiece::set_scale_fix);
	ClassDB::bind_method(D_METHOD("get_scale_fix"), &LineScatterPiece::get_scale_fix);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR3, "scale_fix"), "set_scale_fix", "get_scale_fix");

	ClassDB::bind_method(D_METHOD("set_flip", "v"), &LineScatterPiece::set_flip);
	ClassDB::bind_method(D_METHOD("is_flip"), &LineScatterPiece::is_flip);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "flip"), "set_flip", "is_flip");

	ClassDB::bind_method(D_METHOD("set_y_offset", "v"), &LineScatterPiece::set_y_offset);
	ClassDB::bind_method(D_METHOD("get_y_offset"), &LineScatterPiece::get_y_offset);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "y_offset"), "set_y_offset", "get_y_offset");

	ClassDB::bind_method(D_METHOD("set_snap_bottom", "v"), &LineScatterPiece::set_snap_bottom);
	ClassDB::bind_method(D_METHOD("is_snap_bottom"), &LineScatterPiece::is_snap_bottom);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "snap_bottom"), "set_snap_bottom", "is_snap_bottom");

	ClassDB::bind_method(D_METHOD("set_align_to_normal", "v"), &LineScatterPiece::set_align_to_normal);
	ClassDB::bind_method(D_METHOD("get_align_to_normal"), &LineScatterPiece::get_align_to_normal);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "align_to_normal", PROPERTY_HINT_RANGE, "0,1,0.01"), "set_align_to_normal", "get_align_to_normal");

	ClassDB::bind_method(D_METHOD("set_use_multimesh", "v"), &LineScatterPiece::set_use_multimesh);
	ClassDB::bind_method(D_METHOD("is_use_multimesh"), &LineScatterPiece::is_use_multimesh);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "use_multimesh"), "set_use_multimesh", "is_use_multimesh");

	ClassDB::bind_method(D_METHOD("set_add_collision", "v"), &LineScatterPiece::set_add_collision);
	ClassDB::bind_method(D_METHOD("is_add_collision"), &LineScatterPiece::is_add_collision);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "add_collision"), "set_add_collision", "is_add_collision");

	ClassDB::bind_method(D_METHOD("set_collision_shape", "v"), &LineScatterPiece::set_collision_shape);
	ClassDB::bind_method(D_METHOD("get_collision_shape"), &LineScatterPiece::get_collision_shape);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "collision_shape", PROPERTY_HINT_ENUM, "Auto,Cylinder,Box"), "set_collision_shape", "get_collision_shape");

	ClassDB::bind_method(D_METHOD("set_collision_height", "v"), &LineScatterPiece::set_collision_height);
	ClassDB::bind_method(D_METHOD("get_collision_height"), &LineScatterPiece::get_collision_height);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "collision_height"), "set_collision_height", "get_collision_height");

	ClassDB::bind_method(D_METHOD("set_collision_size_scale", "v"), &LineScatterPiece::set_collision_size_scale);
	ClassDB::bind_method(D_METHOD("get_collision_size_scale"), &LineScatterPiece::get_collision_size_scale);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "collision_size_scale"), "set_collision_size_scale", "get_collision_size_scale");
}

String LineScatterPiece::get_configuration_warning() const {
	if (scene.is_null() && mesh.is_null()) {
		return "Set a scene (.tscn) in 'scene' or a Mesh in 'mesh'.";
	}
	return "";
}

Transform LineScatterPiece::base_transform() const {
	Basis rot(Vector3(
			Math::deg2rad(rotation_fix_degrees.x),
			Math::deg2rad(rotation_fix_degrees.y),
			Math::deg2rad(rotation_fix_degrees.z)));
	if (flip) {
		rot = Basis(Vector3(0, 1, 0), Math_PI) * rot;
	}
	Basis sc(Vector3(scale_fix.x, 0, 0), Vector3(0, scale_fix.y, 0), Vector3(0, 0, scale_fix.z));
	return Transform(rot * sc, Vector3());
}

static void _collect_aabb_lp(Node *node, const Transform &parent_xf, bool is_root, AABB &out_box, bool &has_box) {
	Transform xf = parent_xf;
	if (!is_root) {
		Spatial *sp = Object::cast_to<Spatial>(node);
		if (sp) xf = parent_xf * sp->get_transform();
	}
	MeshInstance *mi = Object::cast_to<MeshInstance>(node);
	if (mi && mi->get_mesh().is_valid()) {
		AABB b = xf.xform(mi->get_mesh()->get_aabb());
		if (has_box) {
			out_box = out_box.merge(b);
		} else {
			out_box = b;
			has_box = true;
		}
	}
	for (int i = 0; i < node->get_child_count(); i++) {
		_collect_aabb_lp(node->get_child(i), xf, false, out_box, has_box);
	}
}

bool LineScatterPiece::prepare() {
	has_col = false;
	Transform base = base_transform();
	if (scene.is_valid()) {
		Node *inst = scene->instance();
		if (!inst) return false;
		if (!Object::cast_to<Spatial>(inst)) {
			WARN_PRINT(String("LineScatterPiece '") + String(get_name()) + "': scene root must be Spatial.");
			memdelete(inst);
			return false;
		}
		AABB box;
		bool has_box = false;
		_collect_aabb_lp(inst, Transform(), true, box, has_box);
		memdelete(inst);
		if (!has_box) {
			WARN_PRINT(String("LineScatterPiece '") + String(get_name()) + "': scene has no MeshInstance.");
			return false;
		}
		aabb = base.xform(box);
	} else if (mesh.is_valid()) {
		aabb = base.xform(mesh->get_aabb());
		if (add_collision) {
			col = _base_slice(mesh, base);
			has_col = true;
		}
	} else {
		return false;
	}
	_compute_extent();
	return true;
}

real_t LineScatterPiece::piece_length() const {
	if (length > 0.0) return length;
	return MAX(ext_max - ext_min, 0.01);
}

Vector3 LineScatterPiece::shift_vector() const {
	Vector3 sh;
	real_t mid = (ext_min + ext_max) * 0.5;
	if (forward_axis == FORWARD_X) {
		sh.x = -mid;
	} else {
		sh.z = -mid;
	}
	if (snap_bottom) sh.y = -aabb.position.y;
	return sh;
}

void LineScatterPiece::apply_settings(Node *node) const {
	if (!node) return;
	GeometryInstance *g = Object::cast_to<GeometryInstance>(node);
	if (g) {
		if (material_override.is_valid()) g->set_material_override(material_override);
		g->set_cast_shadows_setting(cast_shadows ? GeometryInstance::SHADOW_CASTING_SETTING_ON : GeometryInstance::SHADOW_CASTING_SETTING_OFF);
		if (draw_distance > 0.0) {
			bool valid = false;
			node->set("lod_max_distance", draw_distance, &valid);
		}
	}
	for (int i = 0; i < node->get_child_count(); i++) {
		apply_settings(node->get_child(i));
	}
}

bool LineScatterPiece::_col_is_box(const CollisionSlice &c) const {
	if (collision_shape == COLLISION_BOX) return true;
	if (collision_shape == COLLISION_CYLINDER) return false;
	return c.is_box;
}

Ref<Shape> LineScatterPiece::make_collision_shape(const CollisionSlice &c) const {
	if (_col_is_box(c)) {
		Ref<BoxShape> b = memnew(BoxShape());
		b->set_extents(Vector3(c.half.x, c.height * 0.5, c.half.y));
		return b;
	}
	Ref<CylinderShape> cyl = memnew(CylinderShape());
	cyl->set_radius(c.radius);
	cyl->set_height(c.height);
	return cyl;
}

void LineScatterPiece::_compute_extent() {
	real_t lo = aabb.position.x;
	real_t hi = aabb.position.x + aabb.size.x;
	if (forward_axis == FORWARD_Z) {
		lo = aabb.position.z;
		hi = aabb.position.z + aabb.size.z;
	}
	if (include_collision_in_length && has_col) {
		Vector2 r = _col_range(col);
		lo = MIN(lo, r.x);
		hi = MAX(hi, r.y);
	}
	ext_min = lo;
	ext_max = hi;
}

Vector2 LineScatterPiece::_col_range(const CollisionSlice &c) const {
	real_t e, mid;
	if (forward_axis == FORWARD_X) {
		mid = c.center.x;
		e = c.half.x;
	} else {
		mid = c.center.z;
		e = c.half.y;
	}
	if (!_col_is_box(c)) e = c.radius;
	return Vector2(mid - e, mid + e);
}

// ---------- convex hull area (monotone chain) ----------
struct _V2LessLP {
	bool operator()(const Vector2 &a, const Vector2 &b) const {
		if (a.x != b.x) return a.x < b.x;
		return a.y < b.y;
	}
};

static real_t _cross2_lp(const Vector2 &a, const Vector2 &b, const Vector2 &c) {
	return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

static real_t _hull_area_lp(const Vector<Vector2> &points) {
	if (points.size() < 3) return 0.0;
	Vector<Vector2> sorted = points;
	SortArray<Vector2, _V2LessLP> sorter;
	sorter.sort(sorted.ptrw(), sorted.size());

	Vector<Vector2> lower;
	for (int i = 0; i < sorted.size(); i++) {
		const Vector2 &v = sorted[i];
		while (lower.size() >= 2 && _cross2_lp(lower[lower.size() - 2], lower[lower.size() - 1], v) <= 0.0) {
			lower.remove(lower.size() - 1);
		}
		lower.push_back(v);
	}
	Vector<Vector2> upper;
	for (int i = sorted.size() - 1; i >= 0; i--) {
		const Vector2 &v = sorted[i];
		while (upper.size() >= 2 && _cross2_lp(upper[upper.size() - 2], upper[upper.size() - 1], v) <= 0.0) {
			upper.remove(upper.size() - 1);
		}
		upper.push_back(v);
	}
	if (lower.size() > 0) lower.remove(lower.size() - 1);
	if (upper.size() > 0) upper.remove(upper.size() - 1);

	Vector<Vector2> hull = lower;
	for (int i = 0; i < upper.size(); i++) hull.push_back(upper[i]);
	if (hull.size() < 3) return 0.0;
	real_t area = 0.0;
	for (int i = 0; i < hull.size(); i++) {
		const Vector2 &p1 = hull[i];
		const Vector2 &p2 = hull[(i + 1) % hull.size()];
		area += p1.x * p2.y - p2.x * p1.y;
	}
	return Math::abs(area) * 0.5;
}

// the "base" of the mesh (lowest collision_height metres): position, size and shape
LineScatterPiece::CollisionSlice LineScatterPiece::_base_slice(const Ref<Mesh> &m, const Transform &base) const {
	CollisionSlice out;
	PoolVector<Face3> faces = m->get_faces();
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
		real_t hx = MAX(bb.size.x * 0.5 * collision_size_scale, 0.05);
		real_t hz = MAX(bb.size.z * 0.5 * collision_size_scale, 0.05);
		out.center = Vector3(bb.position.x + bb.size.x * 0.5, bb.position.y + hh * 0.5, bb.position.z + bb.size.z * 0.5);
		out.half = Vector2(hx, hz);
		out.radius = MAX(hx, hz);
		out.height = hh;
		out.is_box = true;
		return out;
	}

	real_t h = MAX(MIN(collision_height, max_y - min_y), 0.05);
	real_t limit = min_y + h;
	real_t min_x = 1e6, max_x = -1e6, min_z = 1e6, max_z = -1e6;
	Vector<Vector2> base_pts;
	for (int i = 0; i < pts.size(); i++) {
		const Vector3 &q = pts[i];
		if (q.y <= limit + 0.0001) {
			min_x = MIN(min_x, q.x);
			max_x = MAX(max_x, q.x);
			min_z = MIN(min_z, q.z);
			max_z = MAX(max_z, q.z);
			base_pts.push_back(Vector2(q.x, q.z));
		}
	}
	real_t cx = (min_x + max_x) * 0.5;
	real_t cz = (min_z + max_z) * 0.5;
	Vector2 half(MAX((max_x - min_x) * 0.5 * collision_size_scale, 0.05),
			MAX((max_z - min_z) * 0.5 * collision_size_scale, 0.05));

	// Auto: compare the base's convex hull area with its bounding rectangle.
	// close (>= 0.88) = rectangle/square = Box, otherwise round or detailed = circle around it.
	bool is_box = false;
	real_t bbox_area = (max_x - min_x) * (max_z - min_z);
	if (bbox_area < 0.000001) {
		is_box = true;
	} else if (_hull_area_lp(base_pts) / bbox_area >= 0.88) {
		is_box = true;
	}

	real_t r = 0.05;
	for (int i = 0; i < base_pts.size(); i++) {
		r = MAX(r, Vector2(cx, cz).distance_to(base_pts[i]));
	}
	r *= collision_size_scale;

	out.center = Vector3(cx, min_y + h * 0.5, cz);
	out.half = half;
	out.radius = r;
	out.height = h;
	out.is_box = is_box;
	return out;
}

LineScatterPiece::LineScatterPiece() {
	enabled = true;
	cast_shadows = false;
	draw_distance = 60.0;
	is_start_piece = false;
	is_end_piece = false;
	weight = 1.0;
	forward_axis = FORWARD_X;
	length = 0.0;
	gap = 0.0;
	include_collision_in_length = true;
	rotation_fix_degrees = Vector3(0, 0, 0);
	scale_fix = Vector3(1, 1, 1);
	flip = false;
	y_offset = 0.0;
	snap_bottom = true;
	align_to_normal = 0.0;
	use_multimesh = false;
	add_collision = false;
	collision_shape = COLLISION_AUTO;
	collision_height = 1.0;
	collision_size_scale = 1.0;
	has_col = false;
	ext_min = 0.0;
	ext_max = 0.0;
}
