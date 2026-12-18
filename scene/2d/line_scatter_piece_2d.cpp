#include "line_scatter_piece_2d.h"
#include "scene/2d/sprite.h"

void LineScatterPiece2D::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_enabled", "v"), &LineScatterPiece2D::set_enabled);
	ClassDB::bind_method(D_METHOD("is_enabled"), &LineScatterPiece2D::is_enabled);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "enabled"), "set_enabled", "is_enabled");

	ClassDB::bind_method(D_METHOD("set_scene", "v"), &LineScatterPiece2D::set_scene);
	ClassDB::bind_method(D_METHOD("get_scene"), &LineScatterPiece2D::get_scene);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "scene", PROPERTY_HINT_RESOURCE_TYPE, "PackedScene"), "set_scene", "get_scene");

	ClassDB::bind_method(D_METHOD("set_texture", "v"), &LineScatterPiece2D::set_texture);
	ClassDB::bind_method(D_METHOD("get_texture"), &LineScatterPiece2D::get_texture);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "texture", PROPERTY_HINT_RESOURCE_TYPE, "Texture"), "set_texture", "get_texture");

	ClassDB::bind_method(D_METHOD("set_material_override", "v"), &LineScatterPiece2D::set_material_override);
	ClassDB::bind_method(D_METHOD("get_material_override"), &LineScatterPiece2D::get_material_override);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "material_override", PROPERTY_HINT_RESOURCE_TYPE, "Material"), "set_material_override", "get_material_override");

	ClassDB::bind_method(D_METHOD("set_is_start_piece", "v"), &LineScatterPiece2D::set_is_start_piece);
	ClassDB::bind_method(D_METHOD("get_is_start_piece"), &LineScatterPiece2D::get_is_start_piece);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "is_start_piece"), "set_is_start_piece", "get_is_start_piece");

	ClassDB::bind_method(D_METHOD("set_is_end_piece", "v"), &LineScatterPiece2D::set_is_end_piece);
	ClassDB::bind_method(D_METHOD("get_is_end_piece"), &LineScatterPiece2D::get_is_end_piece);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "is_end_piece"), "set_is_end_piece", "get_is_end_piece");

	ClassDB::bind_method(D_METHOD("set_weight", "v"), &LineScatterPiece2D::set_weight);
	ClassDB::bind_method(D_METHOD("get_weight"), &LineScatterPiece2D::get_weight);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "weight"), "set_weight", "get_weight");

	ClassDB::bind_method(D_METHOD("set_forward_axis", "v"), &LineScatterPiece2D::set_forward_axis);
	ClassDB::bind_method(D_METHOD("get_forward_axis"), &LineScatterPiece2D::get_forward_axis);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "forward_axis", PROPERTY_HINT_ENUM, "X,Y"), "set_forward_axis", "get_forward_axis");

	ClassDB::bind_method(D_METHOD("set_length", "v"), &LineScatterPiece2D::set_length);
	ClassDB::bind_method(D_METHOD("get_length"), &LineScatterPiece2D::get_length);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "length"), "set_length", "get_length");

	ClassDB::bind_method(D_METHOD("set_gap", "v"), &LineScatterPiece2D::set_gap);
	ClassDB::bind_method(D_METHOD("get_gap"), &LineScatterPiece2D::get_gap);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "gap"), "set_gap", "get_gap");

	ClassDB::bind_method(D_METHOD("set_include_collision_in_length", "v"), &LineScatterPiece2D::set_include_collision_in_length);
	ClassDB::bind_method(D_METHOD("is_include_collision_in_length"), &LineScatterPiece2D::is_include_collision_in_length);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "include_collision_in_length"), "set_include_collision_in_length", "is_include_collision_in_length");

	ClassDB::bind_method(D_METHOD("set_align_to_line", "v"), &LineScatterPiece2D::set_align_to_line);
	ClassDB::bind_method(D_METHOD("is_align_to_line"), &LineScatterPiece2D::is_align_to_line);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "align_to_line"), "set_align_to_line", "is_align_to_line");

	ClassDB::bind_method(D_METHOD("set_rotation_fix_degrees", "v"), &LineScatterPiece2D::set_rotation_fix_degrees);
	ClassDB::bind_method(D_METHOD("get_rotation_fix_degrees"), &LineScatterPiece2D::get_rotation_fix_degrees);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "rotation_fix_degrees"), "set_rotation_fix_degrees", "get_rotation_fix_degrees");

	ClassDB::bind_method(D_METHOD("set_scale_fix", "v"), &LineScatterPiece2D::set_scale_fix);
	ClassDB::bind_method(D_METHOD("get_scale_fix"), &LineScatterPiece2D::get_scale_fix);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "scale_fix"), "set_scale_fix", "get_scale_fix");

	ClassDB::bind_method(D_METHOD("set_flip", "v"), &LineScatterPiece2D::set_flip);
	ClassDB::bind_method(D_METHOD("is_flip"), &LineScatterPiece2D::is_flip);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "flip"), "set_flip", "is_flip");

	ClassDB::bind_method(D_METHOD("set_texture_offset", "v"), &LineScatterPiece2D::set_texture_offset);
	ClassDB::bind_method(D_METHOD("get_texture_offset"), &LineScatterPiece2D::get_texture_offset);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "texture_offset"), "set_texture_offset", "get_texture_offset");

	ClassDB::bind_method(D_METHOD("set_use_multimesh", "v"), &LineScatterPiece2D::set_use_multimesh);
	ClassDB::bind_method(D_METHOD("is_use_multimesh"), &LineScatterPiece2D::is_use_multimesh);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "use_multimesh"), "set_use_multimesh", "is_use_multimesh");

	ClassDB::bind_method(D_METHOD("set_add_collision", "v"), &LineScatterPiece2D::set_add_collision);
	ClassDB::bind_method(D_METHOD("is_add_collision"), &LineScatterPiece2D::is_add_collision);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "add_collision"), "set_add_collision", "is_add_collision");

	ClassDB::bind_method(D_METHOD("set_collision_shape", "v"), &LineScatterPiece2D::set_collision_shape);
	ClassDB::bind_method(D_METHOD("get_collision_shape"), &LineScatterPiece2D::get_collision_shape);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "collision_shape", PROPERTY_HINT_ENUM, "Circle,Box"), "set_collision_shape", "get_collision_shape");

	ClassDB::bind_method(D_METHOD("set_collision_height_ratio", "v"), &LineScatterPiece2D::set_collision_height_ratio);
	ClassDB::bind_method(D_METHOD("get_collision_height_ratio"), &LineScatterPiece2D::get_collision_height_ratio);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "collision_height_ratio", PROPERTY_HINT_RANGE, "0.02,1,0.01"), "set_collision_height_ratio", "get_collision_height_ratio");

	ClassDB::bind_method(D_METHOD("set_collision_size_scale", "v"), &LineScatterPiece2D::set_collision_size_scale);
	ClassDB::bind_method(D_METHOD("get_collision_size_scale"), &LineScatterPiece2D::get_collision_size_scale);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "collision_size_scale"), "set_collision_size_scale", "get_collision_size_scale");
}

String LineScatterPiece2D::get_configuration_warning() const {
	if (scene.is_null() && texture.is_null()) {
		return "Set a scene (.tscn) in 'scene' or a Texture in 'texture'.";
	}
	return "";
}

real_t LineScatterPiece2D::_base_rotation() const {
	return Math::deg2rad(rotation_fix_degrees) + (flip ? Math_PI : 0.0);
}

Transform2D LineScatterPiece2D::base_transform() const {
	Transform2D t;
	t.set_rotation_and_scale(_base_rotation(), scale_fix);
	t.elements[2] = texture_offset;
	return t;
}

static void _collect_rect_lp2d(Node *node, const Transform2D &parent_xf, bool is_root, Rect2 &out_box, bool &has_box) {
	Transform2D xf = parent_xf;
	if (!is_root) {
		Node2D *n2 = Object::cast_to<Node2D>(node);
		if (n2) xf = parent_xf * n2->get_transform();
	}
	Sprite *sp = Object::cast_to<Sprite>(node);
	if (sp && sp->get_texture().is_valid()) {
		Rect2 b = xf.xform(sp->get_rect());
		if (has_box) {
			out_box = out_box.merge(b);
		} else {
			out_box = b;
			has_box = true;
		}
	}
	for (int i = 0; i < node->get_child_count(); i++) {
		_collect_rect_lp2d(node->get_child(i), xf, false, out_box, has_box);
	}
}

bool LineScatterPiece2D::prepare() {
	has_col = false;
	Transform2D base = base_transform();
	if (scene.is_valid()) {
		Node *inst = scene->instance();
		if (!inst) return false;
		if (!Object::cast_to<Node2D>(inst)) {
			WARN_PRINT(String("LineScatterPiece2D '") + String(get_name()) + "': scene root must be Node2D.");
			memdelete(inst);
			return false;
		}
		Rect2 box;
		bool has_box = false;
		_collect_rect_lp2d(inst, Transform2D(), true, box, has_box);
		memdelete(inst);
		if (!has_box) {
			WARN_PRINT(String("LineScatterPiece2D '") + String(get_name()) + "': scene has no Sprite.");
			return false;
		}
		rect = base.xform(box);
	} else if (texture.is_valid()) {
		Vector2 ts = texture->get_size();
		rect = base.xform(Rect2(-ts * 0.5, ts));
		if (add_collision) {
			// a slice at the BOTTOM of the texture (in the texture's centered local space, y is down)
			real_t ratio = CLAMP(collision_height_ratio, 0.02, 1.0);
			real_t hw = MAX(ts.x * 0.5 * collision_size_scale, 0.5);
			real_t hh = MAX(ts.y * ratio * 0.5, 0.5);
			Vector2 c_local(0.0, ts.y * 0.5 - hh);
			Vector2 abs_sc(Math::abs(scale_fix.x), Math::abs(scale_fix.y));
			col.center = base.xform(c_local);
			col.half = Vector2(hw * abs_sc.x, hh * abs_sc.y);
			col.radius = MAX(col.half.x, col.half.y);
			has_col = true;
		}
	} else {
		return false;
	}
	_compute_extent();
	return true;
}

real_t LineScatterPiece2D::piece_length() const {
	if (length > 0.0) return length;
	return MAX(ext_max - ext_min, 1.0);
}

// moves the model so the middle of (sprite + collision) along the line sits on the point
Vector2 LineScatterPiece2D::shift_vector() const {
	real_t mid = (ext_min + ext_max) * 0.5;
	if (forward_axis == FORWARD_X) return Vector2(-mid, 0.0);
	return Vector2(0.0, -mid);
}

Transform2D LineScatterPiece2D::collision_offset() const {
	return Transform2D(_base_rotation(), col.center);
}

Ref<Shape2D> LineScatterPiece2D::make_collision_shape() const {
	if (!has_col) return Ref<Shape2D>();
	if (collision_shape == COLLISION_BOX) {
		Ref<RectangleShape2D> r = memnew(RectangleShape2D());
		r->set_extents(col.half);
		return r;
	}
	Ref<CircleShape2D> c = memnew(CircleShape2D());
	c->set_radius(col.radius);
	return c;
}

void LineScatterPiece2D::apply_settings(Node *node) const {
	if (!node) return;
	CanvasItem *ci = Object::cast_to<CanvasItem>(node);
	if (ci && material_override.is_valid()) {
		ci->set_material(material_override);
	}
	for (int i = 0; i < node->get_child_count(); i++) {
		apply_settings(node->get_child(i));
	}
}

void LineScatterPiece2D::_compute_extent() {
	real_t lo, hi;
	if (forward_axis == FORWARD_X) {
		lo = rect.position.x;
		hi = rect.position.x + rect.size.x;
	} else {
		lo = rect.position.y;
		hi = rect.position.y + rect.size.y;
	}
	if (include_collision_in_length && has_col) {
		Vector2 r = _col_range();
		lo = MIN(lo, r.x);
		hi = MAX(hi, r.y);
	}
	ext_min = lo;
	ext_max = hi;
}

// extent of the collision along the line axis (same logic as make_collision_shape)
Vector2 LineScatterPiece2D::_col_range() const {
	int ax = (forward_axis == FORWARD_X) ? 0 : 1;
	if (collision_shape != COLLISION_BOX) {
		real_t mid = col.center[ax];
		return Vector2(mid - col.radius, mid + col.radius);
	}
	Transform2D ct(_base_rotation(), col.center);
	real_t lo = 1e20, hi = -1e20;
	for (int i = 0; i < 4; i++) {
		Vector2 corner((i & 1) ? col.half.x : -col.half.x, (i & 2) ? col.half.y : -col.half.y);
		real_t v = ct.xform(corner)[ax];
		lo = MIN(lo, v);
		hi = MAX(hi, v);
	}
	return Vector2(lo, hi);
}

LineScatterPiece2D::LineScatterPiece2D() {
	enabled = true;
	is_start_piece = false;
	is_end_piece = false;
	weight = 1.0;
	forward_axis = FORWARD_X;
	length = 0.0;
	gap = 0.0;
	include_collision_in_length = true;
	align_to_line = true;
	rotation_fix_degrees = 0.0;
	scale_fix = Vector2(1, 1);
	flip = false;
	texture_offset = Vector2(0, 0);
	use_multimesh = false;
	add_collision = false;
	collision_shape = COLLISION_BOX;
	collision_height_ratio = 0.25;
	collision_size_scale = 1.0;
	has_col = false;
	ext_min = 0.0;
	ext_max = 0.0;
}
