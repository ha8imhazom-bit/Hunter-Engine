#include "scatter_exclude.h"
#include "core/math/math_funcs.h"
#include "core/engine.h"
#include "scene/resources/material.h"
#include "scene/resources/mesh.h"

void ScatterExclude::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_shape_int", "v"), &ScatterExclude::_set_shape_int);
	ClassDB::bind_method(D_METHOD("get_shape_int"), &ScatterExclude::_get_shape_int);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "shape", PROPERTY_HINT_ENUM, "Box,Circle"), "set_shape_int", "get_shape_int");

	ClassDB::bind_method(D_METHOD("set_size_ui", "v"), &ScatterExclude::_set_size_ui);
	ClassDB::bind_method(D_METHOD("get_size_ui"), &ScatterExclude::_get_size_ui);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "size"), "set_size_ui", "get_size_ui");

	ClassDB::bind_method(D_METHOD("set_radius_ui", "v"), &ScatterExclude::_set_radius_ui);
	ClassDB::bind_method(D_METHOD("get_radius_ui"), &ScatterExclude::_get_radius_ui);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "radius"), "set_radius_ui", "get_radius_ui");

	ClassDB::bind_method(D_METHOD("set_margin_ui", "v"), &ScatterExclude::_set_margin_ui);
	ClassDB::bind_method(D_METHOD("get_margin_ui"), &ScatterExclude::_get_margin_ui);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "margin"), "set_margin_ui", "get_margin_ui");

	ClassDB::bind_method(D_METHOD("set_only_items", "v"), &ScatterExclude::_set_only_items);
	ClassDB::bind_method(D_METHOD("get_only_items"), &ScatterExclude::_get_only_items);
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "only_items", PROPERTY_HINT_TYPE_STRING, "4/0:String"), "set_only_items", "get_only_items");

	ClassDB::bind_method(D_METHOD("prepare"), &ScatterExclude::prepare);
	ClassDB::bind_method(D_METHOD("blocks", "world_pos", "item_name", "extra"), &ScatterExclude::blocks, DEFVAL(0.0));
}

void ScatterExclude::_notification(int p_what) {
	if (p_what == NOTIFICATION_READY) {
		if (Engine::get_singleton()->is_editor_hint()) {
			_debug = memnew(ImmediateGeometry());
			Ref<SpatialMaterial> m = memnew(SpatialMaterial());
			m->set_flag(SpatialMaterial::FLAG_UNSHADED, true);
			m->set_albedo(Color(1.0, 0.25, 0.25));
			_debug->set_material_override(m);
			add_child(_debug);
			_redraw();
		}
	}
}

void ScatterExclude::prepare() {
	_inv = get_global_transform().affine_inverse();
}

bool ScatterExclude::blocks(const Vector3 &world_pos, const String &item_name, real_t extra) const {
	if (only_items.size() > 0) {
		bool found = false;
		for (int i = 0; i < only_items.size(); i++) {
			if (String(only_items[i]) == item_name) { found = true; break; }
		}
		if (!found) return false;
	}
	Vector3 p = _inv.xform(world_pos);
	real_t m = margin + extra;
	if (shape == CIRCLE) {
		return Vector2(p.x, p.z).length() <= radius + m;
	}
	return ABS(p.x) <= size.x * 0.5 + m && ABS(p.z) <= size.y * 0.5 + m;
}

void ScatterExclude::_redraw() {
	if (_debug == nullptr) return;
	_debug->clear();
	_debug->begin(Mesh::PRIMITIVE_LINE_STRIP);
	if (shape == CIRCLE) {
		for (int i = 0; i <= 32; i++) {
			real_t a = Math_TAU * real_t(i) / 32.0;
			_debug->add_vertex(Vector3(cos(a), 0.1, sin(a)) * (radius + margin));
		}
	} else {
		real_t hx = size.x * 0.5 + margin;
		real_t hz = size.y * 0.5 + margin;
		_debug->add_vertex(Vector3(-hx, 0.1, -hz));
		_debug->add_vertex(Vector3(hx, 0.1, -hz));
		_debug->add_vertex(Vector3(hx, 0.1, hz));
		_debug->add_vertex(Vector3(-hx, 0.1, hz));
		_debug->add_vertex(Vector3(-hx, 0.1, -hz));
	}
	_debug->end();
}

void ScatterExclude::_set_shape_int(int v) { shape = (ZoneShape)CLAMP(v, 0, 1); _redraw(); }
void ScatterExclude::_set_size_ui(const Vector2 &v) { size = v; _redraw(); }
void ScatterExclude::_set_radius_ui(real_t v) { radius = v; _redraw(); }
void ScatterExclude::_set_margin_ui(real_t v) { margin = v; _redraw(); }
void ScatterExclude::_set_only_items(const Array &v) { only_items = v; }

ScatterExclude::ScatterExclude() {
	shape = CIRCLE;
	size = Vector2(10, 10);
	radius = 5.0;
	margin = 0.0;
	_debug = nullptr;
	_inv = Transform();
}
