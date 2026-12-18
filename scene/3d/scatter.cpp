#include "scatter.h"
#include "scene/3d/physics_body.h"
#include "scene/3d/collision_shape.h"
#include "scene/3d/mesh_instance.h"
#include "scene/3d/multimesh_instance.h"
#include "scene/resources/multimesh.h"
#include "scene/resources/packed_scene.h"
#include "scene/resources/shape.h"
#include "scene/resources/sphere_shape.h"
#include "scene/resources/world.h"
#include "scene/main/scene_tree.h"
#include "servers/physics_server.h"
#include "core/engine.h"
#include "core/math/math_funcs.h"
#include "core/sort_array.h"

static const char *GENERATED_NAME = "_generated";
static const real_t CELL_SIZE = 8.0;
static const real_t AVOID_LIFT = 0.3;

// =====================================================================
void Scatter::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_area_shape_int", "v"), &Scatter::_set_area_shape_int);
	ClassDB::bind_method(D_METHOD("get_area_shape_int"), &Scatter::_get_area_shape_int);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "area_shape", PROPERTY_HINT_ENUM, "Rect,Circle"), "set_area_shape_int", "get_area_shape_int");

	ClassDB::bind_method(D_METHOD("set_area_size_ui", "v"), &Scatter::_set_area_size_ui);
	ClassDB::bind_method(D_METHOD("get_area_size_ui"), &Scatter::_get_area_size_ui);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "area_size"), "set_area_size_ui", "get_area_size_ui");

	ClassDB::bind_method(D_METHOD("set_area_radius_ui", "v"), &Scatter::_set_area_radius_ui);
	ClassDB::bind_method(D_METHOD("get_area_radius_ui"), &Scatter::_get_area_radius_ui);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "area_radius"), "set_area_radius_ui", "get_area_radius_ui");

	ClassDB::bind_method(D_METHOD("set_density_mask", "v"), &Scatter::set_density_mask);
	ClassDB::bind_method(D_METHOD("get_density_mask"), &Scatter::get_density_mask);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "density_mask", PROPERTY_HINT_RESOURCE_TYPE, "Texture"), "set_density_mask", "get_density_mask");

	ClassDB::bind_method(D_METHOD("set_ground_mask", "v"), &Scatter::set_ground_mask);
	ClassDB::bind_method(D_METHOD("get_ground_mask"), &Scatter::get_ground_mask);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "ground_mask", PROPERTY_HINT_LAYERS_3D_PHYSICS), "set_ground_mask", "get_ground_mask");

	ClassDB::bind_method(D_METHOD("set_use_raycast", "v"), &Scatter::set_use_raycast);
	ClassDB::bind_method(D_METHOD("is_use_raycast"), &Scatter::is_use_raycast);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "use_raycast"), "set_use_raycast", "is_use_raycast");

	ClassDB::bind_method(D_METHOD("set_ray_up", "v"), &Scatter::set_ray_up);
	ClassDB::bind_method(D_METHOD("get_ray_up"), &Scatter::get_ray_up);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "ray_up"), "set_ray_up", "get_ray_up");

	ClassDB::bind_method(D_METHOD("set_ray_down", "v"), &Scatter::set_ray_down);
	ClassDB::bind_method(D_METHOD("get_ray_down"), &Scatter::get_ray_down);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "ray_down"), "set_ray_down", "get_ray_down");

	ClassDB::bind_method(D_METHOD("set_floor_name", "v"), &Scatter::set_floor_name);
	ClassDB::bind_method(D_METHOD("get_floor_name"), &Scatter::get_floor_name);
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "floor_name", PROPERTY_HINT_TYPE_STRING, "4/0:String"), "set_floor_name", "get_floor_name");

	ClassDB::bind_method(D_METHOD("set_require_floor", "v"), &Scatter::set_require_floor);
	ClassDB::bind_method(D_METHOD("is_require_floor"), &Scatter::is_require_floor);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "require_floor"), "set_require_floor", "is_require_floor");

	ClassDB::bind_method(D_METHOD("set_cast_from_below", "v"), &Scatter::set_cast_from_below);
	ClassDB::bind_method(D_METHOD("is_cast_from_below"), &Scatter::is_cast_from_below);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "cast_from_below"), "set_cast_from_below", "is_cast_from_below");

	ClassDB::bind_method(D_METHOD("set_avoid_other_bodies", "v"), &Scatter::set_avoid_other_bodies);
	ClassDB::bind_method(D_METHOD("is_avoid_other_bodies"), &Scatter::is_avoid_other_bodies);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "avoid_other_bodies"), "set_avoid_other_bodies", "is_avoid_other_bodies");

	ClassDB::bind_method(D_METHOD("set_blocker_mask", "v"), &Scatter::set_blocker_mask);
	ClassDB::bind_method(D_METHOD("get_blocker_mask"), &Scatter::get_blocker_mask);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "blocker_mask", PROPERTY_HINT_LAYERS_3D_PHYSICS), "set_blocker_mask", "get_blocker_mask");

	ClassDB::bind_method(D_METHOD("set_seed_value", "v"), &Scatter::set_seed_value);
	ClassDB::bind_method(D_METHOD("get_seed_value"), &Scatter::get_seed_value);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "seed_value"), "set_seed_value", "get_seed_value");

	ClassDB::bind_method(D_METHOD("set_seed_from", "v"), &Scatter::set_seed_from);
	ClassDB::bind_method(D_METHOD("get_seed_from"), &Scatter::get_seed_from);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "seed_from"), "set_seed_from", "get_seed_from");

	ClassDB::bind_method(D_METHOD("set_seed_to", "v"), &Scatter::set_seed_to);
	ClassDB::bind_method(D_METHOD("get_seed_to"), &Scatter::get_seed_to);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "seed_to"), "set_seed_to", "get_seed_to");

	ClassDB::bind_method(D_METHOD("set_seed_check_node", "v"), &Scatter::set_seed_check_node);
	ClassDB::bind_method(D_METHOD("get_seed_check_node"), &Scatter::get_seed_check_node);
	ADD_PROPERTY(PropertyInfo(Variant::NODE_PATH, "seed_check_node"), "set_seed_check_node", "get_seed_check_node");

	ClassDB::bind_method(D_METHOD("set_seed_check_radius", "v"), &Scatter::set_seed_check_radius);
	ClassDB::bind_method(D_METHOD("get_seed_check_radius"), &Scatter::get_seed_check_radius);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "seed_check_radius"), "set_seed_check_radius", "get_seed_check_radius");

	ClassDB::bind_method(D_METHOD("set_search_seeds_toggle", "v"), &Scatter::_set_search_seeds_toggle);
	ClassDB::bind_method(D_METHOD("get_search_seeds_toggle"), &Scatter::_get_search_seeds_toggle);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "search_seeds"), "set_search_seeds_toggle", "get_search_seeds_toggle");

	ClassDB::bind_method(D_METHOD("set_chunk_size", "v"), &Scatter::set_chunk_size);
	ClassDB::bind_method(D_METHOD("get_chunk_size"), &Scatter::get_chunk_size);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "chunk_size"), "set_chunk_size", "get_chunk_size");

	ClassDB::bind_method(D_METHOD("set_bake_into_scene", "v"), &Scatter::set_bake_into_scene);
	ClassDB::bind_method(D_METHOD("is_bake_into_scene"), &Scatter::is_bake_into_scene);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "bake_into_scene"), "set_bake_into_scene", "is_bake_into_scene");

	ClassDB::bind_method(D_METHOD("set_generate_at_runtime", "v"), &Scatter::set_generate_at_runtime);
	ClassDB::bind_method(D_METHOD("is_generate_at_runtime"), &Scatter::is_generate_at_runtime);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "generate_at_runtime"), "set_generate_at_runtime", "is_generate_at_runtime");

	ClassDB::bind_method(D_METHOD("set_generate_toggle", "v"), &Scatter::_set_generate_toggle);
	ClassDB::bind_method(D_METHOD("get_generate_toggle"), &Scatter::_get_generate_toggle);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "generate"), "set_generate_toggle", "get_generate_toggle");

	ClassDB::bind_method(D_METHOD("set_clear_toggle", "v"), &Scatter::_set_clear_toggle);
	ClassDB::bind_method(D_METHOD("get_clear_toggle"), &Scatter::_get_clear_toggle);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "clear"), "set_clear_toggle", "get_clear_toggle");

	ClassDB::bind_method(D_METHOD("set_hide_preview_ui", "v"), &Scatter::_set_hide_preview_ui);
	ClassDB::bind_method(D_METHOD("get_hide_preview_ui"), &Scatter::_get_hide_preview_ui);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "hide_preview"), "set_hide_preview_ui", "get_hide_preview_ui");

	ClassDB::bind_method(D_METHOD("build"), &Scatter::build);
	ClassDB::bind_method(D_METHOD("clear_generated"), &Scatter::clear_generated);
	ClassDB::bind_method(D_METHOD("search_best_seed"), &Scatter::search_best_seed);
}

// =====================================================================
// UI toggles
void Scatter::_set_area_shape_int(int v) { area_shape = (AreaShape)CLAMP(v, 0, 1); _redraw_debug(); }
void Scatter::_set_area_size_ui(const Vector2 &v) { area_size = v; _redraw_debug(); }
void Scatter::_set_area_radius_ui(real_t v) { area_radius = v; _redraw_debug(); }
void Scatter::_set_generate_toggle(bool v) {
	if (v && Engine::get_singleton()->is_editor_hint() && is_inside_tree()) build();
}
void Scatter::_set_clear_toggle(bool v) {
	if (v && Engine::get_singleton()->is_editor_hint() && is_inside_tree()) clear_generated();
}
void Scatter::_set_search_seeds_toggle(bool v) {
	if (v && Engine::get_singleton()->is_editor_hint() && is_inside_tree()) search_best_seed();
}
void Scatter::_set_hide_preview_ui(bool v) {
	hide_preview = v;
	for (int i = 0; i < get_child_count(); i++) {
		ImmediateGeometry *ig = Object::cast_to<ImmediateGeometry>(get_child(i));
		if (ig) ig->set_visible(!v);
	}
}

// =====================================================================
// lifecycle
void Scatter::_notification(int p_what) {
	if (p_what == NOTIFICATION_READY) {
		if (Engine::get_singleton()->is_editor_hint()) {
			if (_debug == nullptr) {
				_debug = memnew(ImmediateGeometry());
				Ref<SpatialMaterial> m = memnew(SpatialMaterial());
				m->set_flag(SpatialMaterial::FLAG_UNSHADED, true);
				m->set_albedo(Color(0.2, 1.0, 0.3));
				_debug->set_material_override(m);
				add_child(_debug);
				_debug->set_visible(!hide_preview);
				_redraw_debug();
			}
		} else if (generate_at_runtime || get_node_or_null(NodePath(GENERATED_NAME)) == nullptr) {
			// wait for the first physics frame so the colliders exist in the physics space
			// (same as yield(get_tree(), "physics_frame") in the GDScript version)
			_build_pending = true;
			set_physics_process(true);
		}
	} else if (p_what == NOTIFICATION_PHYSICS_PROCESS) {
		if (_build_pending) {
			_build_pending = false;
			set_physics_process(false);
			build();
		}
	}
}

// =====================================================================
// debug draw
void Scatter::_redraw_debug() {
	if (_debug == nullptr) return;
	_debug->clear();
	_debug->begin(Mesh::PRIMITIVE_LINE_STRIP);
	if (area_shape == CIRCLE) {
		for (int i = 0; i <= 64; i++) {
			real_t a = Math_TAU * real_t(i) / 64.0;
			_debug->add_vertex(Vector3(Math::cos(a), 0.2, Math::sin(a)) * area_radius);
		}
	} else {
		real_t hx = area_size.x * 0.5;
		real_t hz = area_size.y * 0.5;
		_debug->add_vertex(Vector3(-hx, 0.2, -hz));
		_debug->add_vertex(Vector3(hx, 0.2, -hz));
		_debug->add_vertex(Vector3(hx, 0.2, hz));
		_debug->add_vertex(Vector3(-hx, 0.2, hz));
		_debug->add_vertex(Vector3(-hx, 0.2, -hz));
	}
	_debug->end();
}

// =====================================================================
// area helpers
Vector2 Scatter::_extent() const {
	if (area_shape == CIRCLE) return Vector2(area_radius, area_radius) * 2.0;
	return area_size;
}

bool Scatter::_in_area(const Vector2 &p) const {
	if (area_shape == CIRCLE) return p.length() <= area_radius;
	return ABS(p.x) <= area_size.x * 0.5 && ABS(p.y) <= area_size.y * 0.5;
}

Vector2 Scatter::_random_area_point(RandomNumberGenerator *rng) const {
	Vector2 e = _extent();
	real_t rx = rng->randf(); // separate statements: C++ does not define the order of function arguments
	real_t ry = rng->randf();
	return Vector2((rx - 0.5) * e.x, (ry - 0.5) * e.y);
}

Vector<Vector2> Scatter::_grid_points(ScatterItem *item, RandomNumberGenerator *rng) const {
	Vector<Vector2> pts;
	Vector2 e = _extent();
	real_t sp = MAX(item->get_grid_spacing(), 0.5);
	int nx = int(e.x / sp);
	int nz = int(e.y / sp);
	for (int ix = 0; ix < nx; ix++) {
		for (int iz = 0; iz < nz; iz++) {
			Vector2 base((ix + 0.5) * sp - e.x * 0.5, (iz + 0.5) * sp - e.y * 0.5);
			real_t jx = rng->randf_range(-1.0, 1.0);
			real_t jz = rng->randf_range(-1.0, 1.0);
			Vector2 j(jx, jz);
			pts.push_back(base + j * sp * 0.5 * item->get_grid_jitter());
		}
	}
	return pts;
}

real_t Scatter::_mask_value(const Ref<Image> &img, const Vector2 &p) const {
	Vector2 e = _extent();
	real_t u = CLAMP(p.x / e.x + 0.5, 0.0, 0.9999);
	real_t v = CLAMP(p.y / e.y + 0.5, 0.0, 0.9999);
	return img->get_pixel(int(u * img->get_width()), int(v * img->get_height())).r;
}

// =====================================================================
// spatial hash
Vector2 Scatter::_cell_key(real_t x, real_t z) {
	return Vector2(Math::floor(x / CELL_SIZE), Math::floor(z / CELL_SIZE));
}

void Scatter::_register_pos(real_t x, real_t z, real_t r, int idx) {
	Vector2 k = _cell_key(x, z);
	GridEntry e;
	e.x = x; e.z = z; e.r = r; e.idx = idx;
	Vector<GridEntry> &v = _grid[k];
	v.push_back(e);
}

bool Scatter::_is_free(real_t x, real_t z, real_t r, real_t extra, int idx, bool avoid_others, int reach) {
	Vector2 c = _cell_key(x, z);
	for (int dx = -reach; dx <= reach; dx++) {
		for (int dz = -reach; dz <= reach; dz++) {
			Vector2 k(c.x + dx, c.y + dz);
			if (!_grid.has(k)) continue;
			const Vector<GridEntry> &list = _grid[k];
			for (int i = 0; i < list.size(); i++) {
				const GridEntry &e = list[i];
				bool same = (e.idx == idx);
				if (!same && !avoid_others) continue;
				real_t min_d = r + e.r;
				if (same) min_d += extra;
				real_t ddx = e.x - x;
				real_t ddz = e.z - z;
				if (ddx * ddx + ddz * ddz < min_d * min_d) return false;
			}
		}
	}
	return true;
}

// =====================================================================
// raycast
int Scatter::_ray_mask() const {
	if (avoid_other_bodies && require_floor) return ground_mask | blocker_mask;
	return ground_mask;
}

bool Scatter::_matches(Object *collider, const Array &keys) {
	if (!require_floor) return true;
	Node *n = Object::cast_to<Node>(collider);
	for (int depth = 0; depth < 2; depth++) {
		if (!n) break;
		String nm = String(n->get_name()).to_lower();
		for (int i = 0; i < keys.size(); i++) {
			if (nm.find(String(keys[i]).to_lower()) != -1) return true;
		}
		n = n->get_parent();
	}
	return false;
}

Dictionary Scatter::_walk_ray(PhysicsDirectSpaceState *space, const Vector3 &from, const Vector3 &to, const Array &keys, bool from_top) {
	Set<RID> skip;
	int mask = _ray_mask();
	for (int i = 0; i < 8; i++) {
		PhysicsDirectSpaceState::RayResult res;
		bool has = space->intersect_ray(from, to, res, skip, mask);
		if (!has) return Dictionary();
		Object *col = res.collider;
		if (_matches(col, keys)) {
			Dictionary hit;
			hit["position"] = res.position;
			hit["normal"] = res.normal;
			hit["collider"] = col;
			hit["rid"] = res.rid;
			return hit;
		}
		if (from_top && avoid_other_bodies && require_floor) {
			Dictionary blocked;
			blocked["blocked"] = true;
			return blocked;
		}
		CollisionObject *co = Object::cast_to<CollisionObject>(col);
		if (co) skip.insert(co->get_rid());
	}
	return Dictionary();
}

Dictionary Scatter::_find_surface(PhysicsDirectSpaceState *space, const Vector3 &wpos, const Array &keys) {
	Vector3 top = wpos + Vector3(0, 1, 0) * ray_up;
	Vector3 bottom = wpos - Vector3(0, 1, 0) * ray_down;
	Dictionary hit = _walk_ray(space, top, bottom, keys, true);
	if (hit.has("blocked")) return Dictionary();
	if (hit.empty() && cast_from_below) hit = _walk_ray(space, bottom, top, keys, false);
	return hit;
}

bool Scatter::_blocked_nearby(PhysicsDirectSpaceState *space, const Vector3 &wpos, real_t radius, const Array &keys) {
	Ref<SphereShape> sphere = memnew(SphereShape());
	sphere->set_radius(MAX(radius, 0.1));
	PhysicsDirectSpaceState::ShapeResult res[8];
	Set<RID> skip;
	Transform xf(Basis(), wpos + Vector3(0, 1, 0) * (sphere->get_radius() + AVOID_LIFT));
	int count = space->intersect_shape(sphere->get_rid(), xf, 0.0, res, 8, skip, _ray_mask(), true, false);
	for (int i = 0; i < count; i++) {
		Object *col = res[i].collider;
		if (!_matches(col, keys)) return true;
	}
	return false;
}

// =====================================================================
// variant bag
Array Scatter::_new_variant_bag(int n, int last, RandomNumberGenerator *rng) {
	Array bag;
	for (int i = 0; i < n; i++) bag.push_back(i);
	for (int i = n - 1; i > 0; i--) {
		int j = rng->randi() % (i + 1);
		Variant t = bag[i];
		bag.set(i, bag[j]);
		bag.set(j, t);
	}
	if (last != -1 && int(bag[bag.size() - 1]) == last) {
		int k = rng->randi() % (n - 1);
		Variant t2 = bag[n - 1];
		bag.set(n - 1, bag[k]);
		bag.set(k, t2);
	}
	return bag;
}

// =====================================================================
// transform helpers
real_t Scatter::_lowest_y(const Basis &b, const AABB &aabb) const {
	real_t lowest = 1e20;
	for (int i = 0; i < 8; i++) {
		Vector3 corner = aabb.position + aabb.size * Vector3(
			float(i & 1), float((i >> 1) & 1), float((i >> 2) & 1));
		lowest = MIN(lowest, b.xform(corner).y);
	}
	return lowest;
}

Transform Scatter::_make_transform(ScatterItem *item, RandomNumberGenerator *rng,
									  const Vector3 &wpos_in, const Vector3 &normal, const AABB &aabb) const {
										  Vector3 wpos = wpos_in;
										  Vector3 up = Vector3(0, 1, 0).linear_interpolate(normal, item->get_align_to_normal()).normalized();
										  real_t yaw = 0.0;
										  if (item->is_random_yaw()) yaw = rng->randf() * Math_TAU;
										  Basis b = Basis(Vector3(0, 1, 0), yaw);
										  real_t dot = up.dot(Vector3(0, 1, 0));
										  if (dot < 0.9999 && dot > -0.9999) {
											  Vector3 axis = Vector3(0, 1, 0).cross(up).normalized();
											  b = Basis(axis, Vector3(0, 1, 0).angle_to(up)) * b;
										  }
										  if (item->get_random_tilt_deg() > 0.0) {
											  real_t az = rng->randf() * Math_TAU;
											  Vector3 tilt_axis(Math::cos(az), 0.0, Math::sin(az));
											  b = Basis(tilt_axis, rng->randf() * Math::deg2rad(item->get_random_tilt_deg())) * b;
										  }
										  real_t s = rng->randf_range(item->get_scale_min(), item->get_scale_max());
										  Vector2 ys = item->get_y_stretch();
										  real_t sy = s * rng->randf_range(ys.x, ys.y);
										  b = b * Basis(Vector3(s, 0, 0), Vector3(0, sy, 0), Vector3(0, 0, s));
										  if (item->is_snap_bottom_to_surface()) {
											  wpos.y -= _lowest_y(b, aabb);
										  }
										  wpos.y += item->get_y_offset();
										  return get_global_transform().affine_inverse() * Transform(b, wpos);
									  }

									  // =====================================================================
									  // placement
									  int Scatter::_place_item(ScatterItem *item, int idx, PhysicsDirectSpaceState *space,
																  const Vector<ScatterExclude *> &excludes, const Ref<Image> &mask_img, int reach_cells,
									   Dictionary &buckets) {
										  Vector<ScatterItem::VariantData> variants = item->build_variants();
										  if (variants.empty()) {
											  WARN_PRINT(String("Scatter: Item '") + String(item->get_name()) + "' has no scenes/meshes.");
											  return 0;
										  }

										  Ref<RandomNumberGenerator> rng = memnew(RandomNumberGenerator);
										  rng->set_seed(seed_value * 1000 + idx);
										  item->prepare(seed_value + idx);

										  int dist = (int)item->get_distribution();
										  int target = item->get_count();
										  int attempts = target * int(MAX(item->get_search_effort(), 1)) + 50;
										  Vector<Vector2> centers;
										  Vector<Vector2> grid_pts;
										  if (dist == ScatterItem::CLUSTERS) {
											  for (int i = 0; i < int(MAX(item->get_cluster_count(), 1)); i++) {
												  centers.push_back(_random_area_point(rng.ptr()));
											  }
										  } else if (dist == ScatterItem::GRID_JITTER) {
											  grid_pts = _grid_points(item, rng.ptr());
											  target = grid_pts.size();
											  attempts = grid_pts.size();
										  }

										  int placed = 0;
										  Array bag;
										  int last_variant = -1;

										  for (int a = 0; a < attempts; a++) {
											  if (placed >= target) break;

											  Vector2 p;
											  if (dist == ScatterItem::CLUSTERS) {
												  Vector2 c = centers[int(rng->randi() % centers.size())];
												  real_t ang = rng->randf() * Math_TAU;
												  real_t d = Math::sqrt(rng->randf()) * item->get_cluster_radius();
												  p = c + Vector2(Math::cos(ang), Math::sin(ang)) * d;
											  } else if (dist == ScatterItem::GRID_JITTER) {
												  p = grid_pts[a];
											  } else {
												  p = _random_area_point(rng.ptr());
											  }

											  if (!_in_area(p)) continue;
											  if (mask_img.is_valid() && item->is_use_density_mask()) {
												  if (rng->randf() > _mask_value(mask_img, p)) continue;
											  }
											  if (!_is_free(p.x, p.y, item->get_footprint_radius(), item->get_extra_spacing(),
												  idx, item->is_avoid_other_items(), reach_cells)) continue;

											  Vector3 wpos = get_global_transform().xform(Vector3(p.x, 0.0, p.y));
											  bool blocked = false;
											  for (int i = 0; i < excludes.size(); i++) {
												  if (excludes[i]->blocks(wpos, String(item->get_name()), item->get_footprint_radius())) {
													  blocked = true;
													  break;
												  }
											  }
											  if (blocked) continue;
											  if (!item->passes_noise(wpos)) continue;

											  Vector3 normal = Vector3(0, 1, 0);
											  if (use_raycast) {
												  Array keys = floor_name.duplicate(); // a copy: Array assignment shares data, and keys.clear() below must not clear floor_name
												  if (item->get_surface_name() != "") {
													  keys.clear();
													  keys.push_back(item->get_surface_name());
												  }
												  Dictionary hit = _find_surface(space, wpos, keys);
												  if (hit.empty()) continue;
												  wpos = hit["position"];
												  normal = hit["normal"];
												  if (normal.y < 0.0) normal = -normal;
												  if (avoid_other_bodies && require_floor && _blocked_nearby(space, wpos, item->get_footprint_radius(), keys)) continue;
											  }
											  if (wpos.y < item->get_min_height() || wpos.y > item->get_max_height()) continue;
											  real_t slope = Math::rad2deg(Math::acos(CLAMP(normal.y, -1.0, 1.0)));
											  if (slope > item->get_max_slope_deg()) continue;

											  int variant = 0;
											  if (item->is_no_repeat_variants() && variants.size() > 1) {
												  if (bag.empty()) bag = _new_variant_bag(variants.size(), last_variant, rng.ptr());
												  variant = int(bag[bag.size() - 1]);
												  bag.remove(bag.size() - 1);
												  last_variant = variant;
											  } else {
												  variant = int(rng->randi() % variants.size());
											  }

											  const ScatterItem::VariantData &vd = variants[variant];
											  Transform xf = _make_transform(item, rng.ptr(), wpos, normal, vd.aabb);
											  _register_pos(p.x, p.y, item->get_footprint_radius(), idx);

											  int cx = int(Math::floor(p.x / chunk_size));
											  int cz = int(Math::floor(p.y / chunk_size));
											  String ck = String::num_int64(idx) + "_" + String::num_int64(variant) + "_" +
											  String::num_int64(cx) + "_" + String::num_int64(cz);

											  if (!buckets.has(ck)) {
												  Dictionary bk;
												  bk["item"] = item;
												  bk["variant_idx"] = variant;
												  bk["verts"] = vd.verts;
												  bk["xforms"] = Array();
												  buckets[ck] = bk;
											  }
											  Dictionary bk = buckets[ck];
											  Array xforms = bk["xforms"];
											  xforms.push_back(xf);
											  bk["xforms"] = xforms;

											  placed++;
										  }
										  return placed;
									   }

									   Dictionary Scatter::_run_placement(bool verbose) {
										   Vector<ScatterItem *> items;
										   Vector<ScatterExclude *> excludes;
										   for (int i = 0; i < get_child_count(); i++) {
											   Node *c = get_child(i);
											   ScatterItem *item = Object::cast_to<ScatterItem>(c);
											   if (item) {
												   if (item->is_enabled()) items.push_back(item);
												   continue;
											   }
											   ScatterExclude *ex = Object::cast_to<ScatterExclude>(c);
											   if (ex) excludes.push_back(ex);
										   }
										   if (items.empty()) {
											   WARN_PRINT("Scatter: add ScatterItem as child first.");
											   return Dictionary();
										   }
										   for (int i = 0; i < excludes.size(); i++) excludes[i]->prepare();

										   Ref<World> w = get_world();
										   if (w.is_null()) return Dictionary();
										   PhysicsDirectSpaceState *space = w->get_direct_space_state();
										   if (!space) return Dictionary();

										   Ref<Image> mask_img;
										   if (density_mask.is_valid()) {
											   mask_img = density_mask->get_data();
											   if (mask_img.is_valid() && mask_img->is_compressed()) mask_img->decompress();
											   if (mask_img.is_valid()) mask_img->lock();
										   }

										   _grid.clear();
										   real_t max_r = 0.0;
										   for (int i = 0; i < items.size(); i++) {
											   max_r = MAX(max_r, items[i]->get_footprint_radius() + items[i]->get_extra_spacing());
										   }
										   int reach_cells = int(Math::ceil(max_r * 2.0 / CELL_SIZE));

										   Dictionary buckets;
										   for (int i = 0; i < items.size(); i++) {
											   ScatterItem *item = items[i];
											   int n = _place_item(item, i, space, excludes, mask_img, reach_cells, buckets);
											   int wanted = item->get_count();
											   if (verbose) {
												   if ((int)item->get_distribution() == ScatterItem::GRID_JITTER || n >= wanted) {
													   print_line(String("Scatter: ") + String(item->get_name()) + " -> " + String::num_int64(n));
												   } else {
													   print_line(String("Scatter: ") + String(item->get_name()) + " -> " +
													   String::num_int64(n) + " / " + String::num_int64(wanted));
												   }
											   }
										   }

										   if (mask_img.is_valid()) mask_img->unlock();
										   return buckets;
									   }

									   // =====================================================================
									   // spawn
									   void Scatter::_spawn_chunks(Dictionary &buckets) {
										   Spatial *container = memnew(Spatial());
										   container->set_name(GENERATED_NAME);
										   add_child(container);

										   Node *root = nullptr;
										   bool bake = bake_into_scene && Engine::get_singleton()->is_editor_hint();
										   if (bake) {
											   root = get_tree()->get_edited_scene_root();
											   bake = (root != nullptr);
										   }
										   if (bake) container->set_owner(root);

										   Map<ScatterItem *, Vector<ScatterItem::VariantData> > variants_cache;

										   List<Variant> bkeys;
										   buckets.get_key_list(&bkeys);
										   int n = 0;
										   for (const List<Variant>::Element *E = bkeys.front(); E; E = E->next()) {
											   Dictionary bk = buckets[E->get()];
											   Object *item_obj = bk["item"];
		ScatterItem *item = Object::cast_to<ScatterItem>(item_obj);
		if (!item) continue;
											   Array xforms = bk["xforms"];
											   int variant_idx = (int)bk["variant_idx"];

											   if (!variants_cache.has(item)) {
												   variants_cache[item] = item->build_variants();
											   }
											   const Vector<ScatterItem::VariantData> &all_v = variants_cache[item];
											   ScatterItem::VariantData vd;
											   if (variant_idx >= 0 && variant_idx < all_v.size()) vd = all_v[variant_idx];

											   Spatial *chunk = memnew(Spatial());
											   chunk->set_name(String(item->get_name()) + "_" + String::num_int64(n));
											   container->add_child(chunk);
											   if (bake) chunk->set_owner(root);

											   Transform base_xf;
											   if (vd.scene.is_null() && vd.mesh.is_valid()) base_xf = item->mesh_base_transform();

											   Ref<Shape> shape;
											   Transform col_off;
											   if (vd.scene.is_null() && vd.mesh.is_valid() && item->is_add_collision() && vd.has_col) {
												   shape = item->make_collision_shape(vd);
												   col_off = Transform(Basis(), vd.col_center);
											   }

											   // MultiMesh path
											   if (vd.scene.is_null() && vd.mesh.is_valid() && item->is_use_multimesh()) {
												   Ref<MultiMesh> mm = memnew(MultiMesh());
												   mm->set_transform_format(MultiMesh::TRANSFORM_3D);
												   mm->set_instance_count(xforms.size());
												   mm->set_mesh(vd.mesh);
												   for (int i = 0; i < xforms.size(); i++) {
													   Transform t = xforms[i];
													   mm->set_instance_transform(i, t * base_xf);
												   }
												   MultiMeshInstance *mmi = memnew(MultiMeshInstance());
												   mmi->set_name("mm");
												   mmi->set_multimesh(mm);
												   chunk->add_child(mmi);
												   item->apply_settings(mmi);
												   if (bake) mmi->set_owner(root);

												   if (shape.is_valid()) {
													   for (int i = 0; i < xforms.size(); i++) {
														   Transform xf = xforms[i];
														   StaticBody *body = memnew(StaticBody());
														   body->set_transform(xf);
														   CollisionShape *cs = memnew(CollisionShape());
														   cs->set_shape(shape);
														   cs->set_transform(col_off);
														   body->add_child(cs);
														   chunk->add_child(body);
														   if (bake) {
															   body->set_owner(root);
															   cs->set_owner(root);
														   }
													   }
												   }
												   n++;
												   continue;
											   }

											   // per-instance path
											   for (int i = 0; i < xforms.size(); i++) {
												   Transform xf = xforms[i];
												   Spatial *inst = nullptr;
												   Vector<Node *> extra_nodes;
												   bool body_mode = false;

												   if (vd.scene.is_valid()) {
													   Node *inst_node = vd.scene->instance();
													   inst = Object::cast_to<Spatial>(inst_node);
													   if (!inst) {
														   if (inst_node) memdelete(inst_node);
														   continue;
													   }
												   } else if (vd.mesh.is_valid()) {
													   MeshInstance *mi = memnew(MeshInstance());
													   mi->set_mesh(vd.mesh);
													   if (shape.is_valid()) {
														   StaticBody *body = memnew(StaticBody());
														   mi->set_transform(base_xf);
														   CollisionShape *cs = memnew(CollisionShape());
														   cs->set_shape(shape);
														   cs->set_transform(col_off);
														   body->add_child(mi);
														   body->add_child(cs);
														   inst = body;
														   extra_nodes.push_back(mi);
														   extra_nodes.push_back(cs);
														   body_mode = true;
													   } else {
														   inst = mi;
													   }
												   }
												   if (!inst) continue;

												   chunk->add_child(inst);
												   inst->set_transform(body_mode ? xf : (xf * base_xf));
												   item->apply_settings(inst);
												   if (bake) {
													   inst->set_owner(root);
													   for (int ei = 0; ei < extra_nodes.size(); ei++) extra_nodes[ei]->set_owner(root);
												   }
											   }
											   n++;
										   }
									   }

									   // =====================================================================
									   // build / clear
									   void Scatter::build() {
										   clear_generated();
										   Dictionary buckets = _run_placement(true);
										   if (buckets.empty()) return;
										   _spawn_chunks(buckets);
									   }

									   void Scatter::clear_generated() {
										   Node *old = get_node_or_null(NodePath(GENERATED_NAME));
										   if (old) {
											   remove_child(old);
											   memdelete(old);
										   }
									   }

									   // =====================================================================
									   // seed search
									   struct ScatterSeedResult { int seed; int verts; int near_c; int total; };
									   struct ScatterSeedCmp {
										   bool operator()(const ScatterSeedResult &a, const ScatterSeedResult &b) const {
											   if (a.verts != b.verts) return a.verts < b.verts;
											   return a.total > b.total;
										   }
									   };

									   void Scatter::search_best_seed() {
										   Spatial *node = nullptr;
										   if (!seed_check_node.is_empty()) {
											   node = Object::cast_to<Spatial>(get_node_or_null(seed_check_node));
										   }
										   if (!node) {
											   WARN_PRINT("Scatter: set seed_check_node to Player or Position3D first.");
											   return;
										   }
										   Vector3 center = get_global_transform().affine_inverse().xform(node->get_global_transform().origin);

										   int keep_seed = seed_value;
										   Vector<ScatterSeedResult> results;
										   for (int sd = seed_from; sd <= seed_to; sd++) {
											   seed_value = sd;
											   Dictionary buckets = _run_placement(false);
											   int verts = 0, inst = 0, total = 0;
											   List<Variant> bkeys;
											   buckets.get_key_list(&bkeys);
											   for (const List<Variant>::Element *E = bkeys.front(); E; E = E->next()) {
												   Dictionary bk = buckets[E->get()];
												   Array xforms = bk["xforms"];
												   int bk_verts = bk["verts"];
												   for (int i = 0; i < xforms.size(); i++) {
													   Transform t = xforms[i];
													   total++;
													   if (t.origin.distance_to(center) <= seed_check_radius) {
														   verts += bk_verts;
														   inst++;
													   }
												   }
											   }
											   ScatterSeedResult r;
											   r.seed = sd; r.verts = verts; r.near_c = inst; r.total = total;
											   results.push_back(r);
										   }
										   seed_value = keep_seed;
										   if (results.empty()) return;

										   SortArray<ScatterSeedResult, ScatterSeedCmp> sorter;
										   sorter.sort(results.ptrw(), results.size());

										   print_line("---------- Scatter: Best Seeds ----------");
										   for (int i = 0; i < int(MIN(5, results.size())); i++) {
											   const ScatterSeedResult &r = results[i];
											   print_line(String("Seed ") + String::num_int64(r.seed) +
											   ": ~" + String::num_int64(r.verts) + " verts, " +
											   String::num_int64(r.near_c) + " near (" +
											   String::num_int64(r.total) + " total)");
										   }
										   const ScatterSeedResult &worst = results[results.size() - 1];
										   print_line(String("Worst Seed ") + String::num_int64(worst.seed) +
										   ": ~" + String::num_int64(worst.verts) + " verts");
										   seed_value = results[0].seed;
										   print_line(String("seed_value set to ") + String::num_int64(seed_value) + ". Press Generate to apply.");
									   }

									   // =====================================================================
									   // constructor
									   Scatter::Scatter() {
										   area_shape = RECT;
										   area_size = Vector2(200, 200);
										   area_radius = 100.0;

										   ground_mask = 1;
										   use_raycast = true;
										   ray_up = 200.0;
										   ray_down = 200.0;
										   require_floor = true;
										   cast_from_below = true;
										   avoid_other_bodies = true;
										   blocker_mask = 1048575;

										   floor_name = Array();
										   floor_name.push_back(String("floor"));

										   seed_value = 1;
										   seed_from = 1;
										   seed_to = 30;
										   seed_check_radius = 35.0;
										   chunk_size = 32.0;

										   bake_into_scene = true;
										   generate_at_runtime = false;
										   hide_preview = false;

										   _debug = nullptr;
										   _build_pending = false;
									   }
