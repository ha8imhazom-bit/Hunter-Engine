#include "scatter_exclude_2d.h"
#include "core/engine.h"
#include "core/math/math_funcs.h"

void ScatterExclude2D::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_shape_int", "v"), &ScatterExclude2D::_set_shape_int);
	ClassDB::bind_method(D_METHOD("get_shape_int"), &ScatterExclude2D::_get_shape_int);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "shape", PROPERTY_HINT_ENUM, "Box,Circle"), "set_shape_int", "get_shape_int");

	ClassDB::bind_method(D_METHOD("set_size_ui", "v"), &ScatterExclude2D::_set_size_ui);
	ClassDB::bind_method(D_METHOD("get_size_ui"), &ScatterExclude2D::_get_size_ui);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "size"), "set_size_ui", "get_size_ui");

	ClassDB::bind_method(D_METHOD("set_radius_ui", "v"), &ScatterExclude2D::_set_radius_ui);
	ClassDB::bind_method(D_METHOD("get_radius_ui"), &ScatterExclude2D::_get_radius_ui);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "radius"), "set_radius_ui", "get_radius_ui");

	ClassDB::bind_method(D_METHOD("set_margin_ui", "v"), &ScatterExclude2D::_set_margin_ui);
	ClassDB::bind_method(D_METHOD("get_margin_ui"), &ScatterExclude2D::_get_margin_ui);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "margin"), "set_margin_ui", "get_margin_ui");

	ClassDB::bind_method(D_METHOD("set_only_items", "v"), &ScatterExclude2D::_set_only_items);
	ClassDB::bind_method(D_METHOD("get_only_items"), &ScatterExclude2D::_get_only_items);
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "only_items", PROPERTY_HINT_TYPE_STRING, "4/0:String"), "set_only_items", "get_only_items");

	ClassDB::bind_method(D_METHOD("prepare"), &ScatterExclude2D::prepare);
	ClassDB::bind_method(D_METHOD("blocks", "world_pos", "item_name", "extra"), &ScatterExclude2D::blocks, DEFVAL(0.0));
}

void ScatterExclude2D::_notification(int p_what) {
	if (p_what == NOTIFICATION_DRAW) {
		if (!Engine::get_singleton()->is_editor_hint()) return;
		Color col(1.0, 0.25, 0.25);
		Vector<Vector2> pts;
		if (shape == CIRCLE) {
			for (int i = 0; i <= 48; i++) {
				real_t a = Math_TAU * real_t(i) / 48.0;
				pts.push_back(Vector2(Math::cos(a), Math::sin(a)) * (radius + margin));
			}
		} else {
			real_t hx = size.x * 0.5 + margin;
			real_t hy = size.y * 0.5 + margin;
			pts.push_back(Vector2(-hx, -hy));
			pts.push_back(Vector2(hx, -hy));
			pts.push_back(Vector2(hx, hy));
			pts.push_back(Vector2(-hx, hy));
			pts.push_back(Vector2(-hx, -hy));
		}
		draw_polyline(pts, col, 2.0);
	}
}

void ScatterExclude2D::prepare() {
	_inv = get_global_transform().affine_inverse();
}

bool ScatterExclude2D::blocks(const Vector2 &world_pos, const String &item_name, real_t extra) const {
	if (only_items.size() > 0) {
		bool found = false;
		for (int i = 0; i < only_items.size(); i++) {
			if (String(only_items[i]) == item_name) {
				found = true;
				break;
			}
		}
		if (!found) return false;
	}
	Vector2 p = _inv.xform(world_pos);
	real_t m = margin + extra;
	if (shape == CIRCLE) {
		return p.length() <= radius + m;
	}
	return ABS(p.x) <= size.x * 0.5 + m && ABS(p.y) <= size.y * 0.5 + m;
}

void ScatterExclude2D::_set_shape_int(int v) {
	shape = (ZoneShape)CLAMP(v, 0, 1);
	update();
}
void ScatterExclude2D::_set_size_ui(const Vector2 &v) {
	size = v;
	update();
}
void ScatterExclude2D::_set_radius_ui(real_t v) {
	radius = v;
	update();
}
void ScatterExclude2D::_set_margin_ui(real_t v) {
	margin = v;
	update();
}
void ScatterExclude2D::_set_only_items(const Array &v) { only_items = v; }

ScatterExclude2D::ScatterExclude2D() {
	shape = CIRCLE;
	size = Vector2(256, 256);
	radius = 128.0;
	margin = 0.0;
	_inv = Transform2D();
}
