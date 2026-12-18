#include "scatter_2d.h"
#include "scene/2d/physics_body_2d.h"
#include "scene/2d/collision_shape_2d.h"
#include "scene/2d/sprite.h"
#include "scene/2d/multimesh_instance_2d.h"
#include "scene/2d/y_sort.h"
#include "scene/resources/multimesh.h"
#include "scene/resources/primitive_meshes.h"
#include "scene/resources/packed_scene.h"
#include "scene/resources/shape_2d.h"
#include "scene/resources/world_2d.h"
#include "scene/main/scene_tree.h"
#include "servers/physics_2d_server.h"
#include "core/engine.h"
#include "core/math/math_funcs.h"
#include "core/sort_array.h"

static const char *GENERATED_NAME_2D = "_generated";
static const real_t CELL_SIZE_2D = 128.0;

// =====================================================================
void Scatter2D::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_area_shape_int", "v"), &Scatter2D::_set_area_shape_int);
	ClassDB::bind_method(D_METHOD("get_area_shape_int"), &Scatter2D::_get_area_shape_int);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "area_shape", PROPERTY_HINT_ENUM, "Rect,Circle"), "set_area_shape_int", "get_area_shape_int");

	ClassDB::bind_method(D_METHOD("set_area_size_ui", "v"), &Scatter2D::_set_area_size_ui);
	ClassDB::bind_method(D_METHOD("get_area_size_ui"), &Scatter2D::_get_area_size_ui);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "area_size"), "set_area_size_ui", "get_area_size_ui");

	ClassDB::bind_method(D_METHOD("set_area_radius_ui", "v"), &Scatter2D::_set_area_radius_ui);
	ClassDB::bind_method(D_METHOD("get_area_radius_ui"), &Scatter2D::_get_area_radius_ui);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "area_radius"), "set_area_radius_ui", "get_area_radius_ui");

	ClassDB::bind_method(D_METHOD("set_density_mask", "v"), &Scatter2D::set_density_mask);
	ClassDB::bind_method(D_METHOD("get_density_mask"), &Scatter2D::get_density_mask);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "density_mask", PROPERTY_HINT_RESOURCE_TYPE, "Texture"), "set_density_mask", "get_density_mask");

	ClassDB::bind_method(D_METHOD("set_use_physics", "v"), &Scatter2D::set_use_physics);
	ClassDB::bind_method(D_METHOD("is_use_physics"), &Scatter2D::is_use_physics);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "use_physics"), "set_use_physics", "is_use_physics");

	ClassDB::bind_method(D_METHOD("set_ground_mask", "v"), &Scatter2D::set_ground_mask);
	ClassDB::bind_method(D_METHOD("get_ground_mask"), &Scatter2D::get_ground_mask);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "ground_mask", PROPERTY_HINT_LAYERS_2D_PHYSICS), "set_ground_mask", "get_ground_mask");

	ClassDB::bind_method(D_METHOD("set_floor_name", "v"), &Scatter2D::set_floor_name);
	ClassDB::bind_method(D_METHOD("get_floor_name"), &Scatter2D::get_floor_name);
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "floor_name", PROPERTY_HINT_TYPE_STRING, "4/0:String"), "set_floor_name", "get_floor_name");

	ClassDB::bind_method(D_METHOD("set_require_ground", "v"), &Scatter2D::set_require_ground);
	ClassDB::bind_method(D_METHOD("is_require_ground"), &Scatter2D::is_require_ground);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "require_ground"), "set_require_ground", "is_require_ground");

	ClassDB::bind_method(D_METHOD("set_avoid_other_bodies", "v"), &Scatter2D::set_avoid_other_bodies);
	ClassDB::bind_method(D_METHOD("is_avoid_other_bodies"), &Scatter2D::is_avoid_other_bodies);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "avoid_other_bodies"), "set_avoid_other_bodies", "is_avoid_other_bodies");

	ClassDB::bind_method(D_METHOD("set_blocker_mask", "v"), &Scatter2D::set_blocker_mask);
	ClassDB::bind_method(D_METHOD("get_blocker_mask"), &Scatter2D::get_blocker_mask);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "blocker_mask", PROPERTY_HINT_LAYERS_2D_PHYSICS), "set_blocker_mask", "get_blocker_mask");

	ClassDB::bind_method(D_METHOD("set_y_sort_children", "v"), &Scatter2D::set_y_sort_children);
	ClassDB::bind_method(D_METHOD("is_y_sort_children"), &Scatter2D::is_y_sort_children);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "y_sort_children"), "set_y_sort_children", "is_y_sort_children");

	ClassDB::bind_method(D_METHOD("set_seed_value", "v"), &Scatter2D::set_seed_value);
	ClassDB::bind_method(D_METHOD("get_seed_value"), &Scatter2D::get_seed_value);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "seed_value"), "set_seed_value", "get_seed_value");

	ClassDB::bind_method(D_METHOD("set_seed_from", "v"), &Scatter2D::set_seed_from);
	ClassDB::bind_method(D_METHOD("get_seed_from"), &Scatter2D::get_seed_from);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "seed_from"), "set_seed_from", "get_seed_from");

	ClassDB::bind_method(D_METHOD("set_seed_to", "v"), &Scatter2D::set_seed_to);
	ClassDB::bind_method(D_METHOD("get_seed_to"), &Scatter2D::get_seed_to);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "seed_to"), "set_seed_to", "get_seed_to");

	ClassDB::bind_method(D_METHOD("set_seed_check_node", "v"), &Scatter2D::set_seed_check_node);
	ClassDB::bind_method(D_METHOD("get_seed_check_node"), &Scatter2D::get_seed_check_node);
	ADD_PROPERTY(PropertyInfo(Variant::NODE_PATH, "seed_check_node"), "set_seed_check_node", "get_seed_check_node");

	ClassDB::bind_method(D_METHOD("set_seed_check_radius", "v"), &Scatter2D::set_seed_check_radius);
	ClassDB::bind_method(D_METHOD("get_seed_check_radius"), &Scatter2D::get_seed_check_radius);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "seed_check_radius"), "set_seed_check_radius", "get_seed_check_radius");

	ClassDB::bind_method(D_METHOD("set_search_seeds_toggle", "v"), &Scatter2D::_set_search_seeds_toggle);
	ClassDB::bind_method(D_METHOD("get_search_seeds_toggle"), &Scatter2D::_get_search_seeds_toggle);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "search_seeds"), "set_search_seeds_toggle", "get_search_seeds_toggle");

	ClassDB::bind_method(D_METHOD("set_chunk_size", "v"), &Scatter2D::set_chunk_size);
	ClassDB::bind_method(D_METHOD("get_chunk_size"), &Scatter2D::get_chunk_size);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "chunk_size"), "set_chunk_size", "get_chunk_size");

	ClassDB::bind_method(D_METHOD("set_bake_into_scene", "v"), &Scatter2D::set_bake_into_scene);
	ClassDB::bind_method(D_METHOD("is_bake_into_scene"), &Scatter2D::is_bake_into_scene);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "bake_into_scene"), "set_bake_into_scene", "is_bake_into_scene");

	ClassDB::bind_method(D_METHOD("set_generate_at_runtime", "v"), &Scatter2D::set_generate_at_runtime);
	ClassDB::bind_method(D_METHOD("is_generate_at_runtime"), &Scatter2D::is_generate_at_runtime);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "generate_at_runtime"), "set_generate_at_runtime", "is_generate_at_runtime");

	ClassDB::bind_method(D_METHOD("set_generate_toggle", "v"), &Scatter2D::_set_generate_toggle);
	ClassDB::bind_method(D_METHOD("get_generate_toggle"), &Scatter2D::_get_generate_toggle);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "generate"), "set_generate_toggle", "get_generate_toggle");

	ClassDB::bind_method(D_METHOD("set_clear_toggle", "v"), &Scatter2D::_set_clear_toggle);
	ClassDB::bind_method(D_METHOD("get_clear_toggle"), &Scatter2D::_get_clear_toggle);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "clear"), "set_clear_toggle", "get_clear_toggle");

	ClassDB::bind_method(D_METHOD("set_hide_preview_ui", "v"), &Scatter2D::_set_hide_preview_ui);
	ClassDB::bind_method(D_METHOD("get_hide_preview_ui"), &Scatter2D::_get_hide_preview_ui);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "hide_preview"), "set_hide_preview_ui", "get_hide_preview_ui");

	ClassDB::bind_method(D_METHOD("build"), &Scatter2D::build);
	ClassDB::bind_method(D_METHOD("clear_generated"), &Scatter2D::clear_generated);
	ClassDB::bind_method(D_METHOD("search_best_seed"), &Scatter2D::search_best_seed);
}

// =====================================================================
// UI toggles
void Scatter2D::_set_area_shape_int(int v) {
	area_shape = (AreaShape)CLAMP(v, 0, 1);
	update();
}
void Scatter2D::_set_area_size_ui(const Vector2 &v) {
	area_size = v;
	update();
}
void Scatter2D::_set_area_radius_ui(real_t v) {
	area_radius = v;
	update();
}
void Scatter2D::_set_generate_toggle(bool v) {
	if (v && Engine::get_singleton()->is_editor_hint() && is_inside_tree()) build();
}
void Scatter2D::_set_clear_toggle(bool v) {
	if (v && Engine::get_singleton()->is_editor_hint() && is_inside_tree()) clear_generated();
}
void Scatter2D::_set_search_seeds_toggle(bool v) {
	if (v && Engine::get_singleton()->is_editor_hint() && is_inside_tree()) search_best_seed();
}
void Scatter2D::_set_hide_preview_ui(bool v) {
	hide_preview = v;
	update();
}

// =====================================================================
// lifecycle
void Scatter2D::_notification(int p_what) {
	if (p_what == NOTIFICATION_READY) {
		if (Engine::get_singleton()->is_editor_hint()) {
			update();
		} else if (generate_at_runtime || get_node_or_null(NodePath(GENERATED_NAME_2D)) == nullptr) {
			// wait for the first physics frame so the colliders exist in the physics space
			_build_pending = true;
			set_physics_process(true);
		}
	} else if (p_what == NOTIFICATION_PHYSICS_PROCESS) {
		if (_build_pending) {
			_build_pending = false;
			set_physics_process(false);
			build();
		}
	} else if (p_what == NOTIFICATION_DRAW) {
		// editor preview of the scatter area
		if (!Engine::get_singleton()->is_editor_hint() || hide_preview) return;
		Color col(0.2, 1.0, 0.3);
		Vector<Vector2> pts;
		if (area_shape == CIRCLE) {
			for (int i = 0; i <= 64; i++) {
				real_t a = Math_TAU * real_t(i) / 64.0;
				pts.push_back(Vector2(Math::cos(a), Math::sin(a)) * area_radius);
			}
		} else {
			real_t hx = area_size.x * 0.5;
			real_t hy = area_size.y * 0.5;
			pts.push_back(Vector2(-hx, -hy));
			pts.push_back(Vector2(hx, -hy));
			pts.push_back(Vector2(hx, hy));
			pts.push_back(Vector2(-hx, hy));
			pts.push_back(Vector2(-hx, -hy));
		}
		draw_polyline(pts, col, 2.0);
	}
}

// =====================================================================
// area helpers
Vector2 Scatter2D::_extent() const {
	if (area_shape == CIRCLE) return Vector2(area_radius, area_radius) * 2.0;
	return area_size;
}

bool Scatter2D::_in_area(const Vector2 &p) const {
	if (area_shape == CIRCLE) return p.length() <= area_radius;
	return ABS(p.x) <= area_size.x * 0.5 && ABS(p.y) <= area_size.y * 0.5;
}

Vector2 Scatter2D::_random_area_point(RandomNumberGenerator *rng) const {
	Vector2 e = _extent();
	real_t rx = rng->randf(); // separate statements: C++ does not define the order of function arguments
	real_t ry = rng->randf();
	return Vector2((rx - 0.5) * e.x, (ry - 0.5) * e.y);
}

Vector<Vector2> Scatter2D::_grid_points(ScatterItem2D *item, RandomNumberGenerator *rng) const {
	Vector<Vector2> pts;
	Vector2 e = _extent();
	real_t sp = MAX(item->get_grid_spacing(), 1.0);
	int nx = int(e.x / sp);
	int ny = int(e.y / sp);
	for (int ix = 0; ix < nx; ix++) {
		for (int iy = 0; iy < ny; iy++) {
			Vector2 base((ix + 0.5) * sp - e.x * 0.5, (iy + 0.5) * sp - e.y * 0.5);
			real_t jx = rng->randf_range(-1.0, 1.0);
			real_t jy = rng->randf_range(-1.0, 1.0);
			Vector2 j(jx, jy);
			pts.push_back(base + j * sp * 0.5 * item->get_grid_jitter());
		}
	}
	return pts;
}

real_t Scatter2D::_mask_value(const Ref<Image> &img, const Vector2 &p) const {
	Vector2 e = _extent();
	real_t u = CLAMP(p.x / e.x + 0.5, 0.0, 0.9999);
	real_t v = CLAMP(p.y / e.y + 0.5, 0.0, 0.9999);
	return img->get_pixel(int(u * img->get_width()), int(v * img->get_height())).r;
}

// =====================================================================
// spatial hash
Vector2 Scatter2D::_cell_key(real_t x, real_t y) {
	return Vector2(Math::floor(x / CELL_SIZE_2D), Math::floor(y / CELL_SIZE_2D));
}

void Scatter2D::_register_pos(real_t x, real_t y, real_t r, int idx) {
	Vector2 k = _cell_key(x, y);
	GridEntry e;
	e.x = x;
	e.y = y;
	e.r = r;
	e.idx = idx;
	Vector<GridEntry> &v = _grid[k];
	v.push_back(e);
}

bool Scatter2D::_is_free(real_t x, real_t y, real_t r, real_t extra, int idx, bool avoid_others, int reach) {
	Vector2 c = _cell_key(x, y);
	for (int dx = -reach; dx <= reach; dx++) {
		for (int dy = -reach; dy <= reach; dy++) {
			Vector2 k(c.x + dx, c.y + dy);
			if (!_grid.has(k)) continue;
			const Vector<GridEntry> &list = _grid[k];
			for (int i = 0; i < list.size(); i++) {
				const GridEntry &e = list[i];
				bool same = (e.idx == idx);
				if (!same && !avoid_others) continue;
				real_t min_d = r + e.r;
				if (same) min_d += extra;
				real_t ddx = e.x - x;
				real_t ddy = e.y - y;
				if (ddx * ddx + ddy * ddy < min_d * min_d) return false;
			}
		}
	}
	return true;
}

// =====================================================================
// physics checks (2D)
bool Scatter2D::_is_floor(Object *collider, const Array &keys) const {
	Node *n = Object::cast_to<Node>(collider);
	for (int depth = 0; depth < 2; depth++) {
		if (!n) break;
		String nm = String(n->get_name()).to_lower();
		for (int i = 0; i < keys.size(); i++) {
			String k = String(keys[i]).to_lower();
			if (k != "" && nm.find(k) != -1) return true;
		}
		n = n->get_parent();
	}
	return false;
}

bool Scatter2D::_physics_ok(Physics2DDirectSpaceState *space, const Vector2 &wpos, const Array &keys, const Ref<CircleShape2D> &probe) const {
	Set<RID> skip;
	if (require_ground) {
		Physics2DDirectSpaceState::ShapeResult res[32];
		int c = space->intersect_point(wpos, res, 32, skip, ground_mask, true, true);
		bool ok = false;
		for (int i = 0; i < c; i++) {
			if (_is_floor(res[i].collider, keys)) {
				ok = true;
				break;
			}
		}
		if (!ok) return false;
	}
	if (avoid_other_bodies) {
		Physics2DDirectSpaceState::ShapeResult res[32];
		int c = space->intersect_shape(probe->get_rid(), Transform2D(0.0, wpos), Vector2(), 0.0, res, 32, skip, blocker_mask, true, false);
		for (int i = 0; i < c; i++) {
			if (!_is_floor(res[i].collider, keys)) return false;
		}
	}
	return true;
}

// =====================================================================
// variant bag
Array Scatter2D::_new_variant_bag(int n, int last, RandomNumberGenerator *rng) {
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
// transform
Transform2D Scatter2D::_make_transform(ScatterItem2D *item, RandomNumberGenerator *rng, const Vector2 &p) const {
	real_t rot = 0.0;
	if (item->get_random_rotation_deg() > 0.0) {
		rot = Math::deg2rad(rng->randf_range(-item->get_random_rotation_deg(), item->get_random_rotation_deg()));
	}
	real_t s = rng->randf_range(item->get_scale_min(), item->get_scale_max());
	Vector2 ys = item->get_y_stretch();
	real_t sy = s * rng->randf_range(ys.x, ys.y);
	real_t sx = s;
	if (item->is_random_flip_h() && (rng->randi() & 1)) sx = -sx;

	Transform2D xf;
	xf.set_rotation_and_scale(rot, Size2(sx, sy));
	xf.elements[2] = p;
	return xf;
}

// =====================================================================
// placement
int Scatter2D::_place_item(ScatterItem2D *item, int idx, Physics2DDirectSpaceState *space,
		const Vector<ScatterExclude2D *> &excludes, const Ref<Image> &mask_img, int reach_cells,
		Dictionary &buckets) {
	Vector<ScatterItem2D::VariantData> variants = item->build_variants();
	if (variants.empty()) {
		WARN_PRINT(String("Scatter2D: Item '") + String(item->get_name()) + "' has no scenes/textures.");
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
	if (dist == ScatterItem2D::CLUSTERS) {
		for (int i = 0; i < int(MAX(item->get_cluster_count(), 1)); i++) {
			centers.push_back(_random_area_point(rng.ptr()));
		}
	} else if (dist == ScatterItem2D::GRID_JITTER) {
		grid_pts = _grid_points(item, rng.ptr());
		target = grid_pts.size();
		attempts = grid_pts.size();
	}

	// physics probe + floor keys (computed once per item)
	Ref<CircleShape2D> probe;
	Array keys = floor_name.duplicate(); // a copy, so the per-item override below doesn't touch floor_name
	if (item->get_surface_name() != "") {
		keys.clear();
		keys.push_back(item->get_surface_name());
	}
	if (use_physics && space) {
		probe = Ref<CircleShape2D>(memnew(CircleShape2D()));
		probe->set_radius(MAX(item->get_footprint_radius(), 0.5));
	}

	int placed = 0;
	Array bag;
	int last_variant = -1;

	for (int a = 0; a < attempts; a++) {
		if (placed >= target) break;

		Vector2 p;
		if (dist == ScatterItem2D::CLUSTERS) {
			Vector2 c = centers[int(rng->randi() % centers.size())];
			real_t ang = rng->randf() * Math_TAU;
			real_t d = Math::sqrt(rng->randf()) * item->get_cluster_radius();
			p = c + Vector2(Math::cos(ang), Math::sin(ang)) * d;
		} else if (dist == ScatterItem2D::GRID_JITTER) {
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

		Vector2 wpos = get_global_transform().xform(p);
		bool blocked = false;
		for (int i = 0; i < excludes.size(); i++) {
			if (excludes[i]->blocks(wpos, String(item->get_name()), item->get_footprint_radius())) {
				blocked = true;
				break;
			}
		}
		if (blocked) continue;
		if (!item->passes_noise(wpos)) continue;

		if (use_physics && space && probe.is_valid()) {
			if (!_physics_ok(space, wpos, keys, probe)) continue;
		}

		int variant = 0;
		if (item->is_no_repeat_variants() && variants.size() > 1) {
			if (bag.empty()) bag = _new_variant_bag(variants.size(), last_variant, rng.ptr());
			variant = int(bag[bag.size() - 1]);
			bag.remove(bag.size() - 1);
			last_variant = variant;
		} else {
			variant = int(rng->randi() % variants.size());
		}

		const ScatterItem2D::VariantData &vd = variants[variant];
		Transform2D xf = _make_transform(item, rng.ptr(), p);
		_register_pos(p.x, p.y, item->get_footprint_radius(), idx);

		int cx = int(Math::floor(p.x / chunk_size));
		int cy = int(Math::floor(p.y / chunk_size));
		String ck = String::num_int64(idx) + "_" + String::num_int64(variant) + "_" +
				String::num_int64(cx) + "_" + String::num_int64(cy);

		if (!buckets.has(ck)) {
			Dictionary bk;
			bk["item"] = item;
			bk["variant_idx"] = variant;
			bk["cost"] = vd.cost;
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

Dictionary Scatter2D::_run_placement(bool verbose) {
	Vector<ScatterItem2D *> items;
	Vector<ScatterExclude2D *> excludes;
	for (int i = 0; i < get_child_count(); i++) {
		Node *c = get_child(i);
		ScatterItem2D *item = Object::cast_to<ScatterItem2D>(c);
		if (item) {
			if (item->is_enabled()) items.push_back(item);
			continue;
		}
		ScatterExclude2D *ex = Object::cast_to<ScatterExclude2D>(c);
		if (ex) excludes.push_back(ex);
	}
	if (items.empty()) {
		WARN_PRINT("Scatter2D: add ScatterItem2D as child first.");
		return Dictionary();
	}
	for (int i = 0; i < excludes.size(); i++) excludes[i]->prepare();

	Physics2DDirectSpaceState *space = nullptr;
	if (use_physics) {
		Ref<World2D> w = get_world_2d();
		if (w.is_null()) return Dictionary();
		space = w->get_direct_space_state();
		if (!space) return Dictionary();
	}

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
	int reach_cells = int(Math::ceil(max_r * 2.0 / CELL_SIZE_2D));

	Dictionary buckets;
	for (int i = 0; i < items.size(); i++) {
		ScatterItem2D *item = items[i];
		int n = _place_item(item, i, space, excludes, mask_img, reach_cells, buckets);
		int wanted = item->get_count();
		if (verbose) {
			if ((int)item->get_distribution() == ScatterItem2D::GRID_JITTER || n >= wanted) {
				print_line(String("Scatter2D: ") + String(item->get_name()) + " -> " + String::num_int64(n));
			} else {
				print_line(String("Scatter2D: ") + String(item->get_name()) + " -> " +
						String::num_int64(n) + " / " + String::num_int64(wanted));
			}
		}
	}

	if (mask_img.is_valid()) mask_img->unlock();
	return buckets;
}

// =====================================================================
// spawn
void Scatter2D::_spawn_chunks(Dictionary &buckets) {
	Node2D *container = nullptr;
	if (y_sort_children) {
		container = memnew(YSort());
	} else {
		container = memnew(Node2D());
	}
	container->set_name(GENERATED_NAME_2D);
	add_child(container);

	Node *root = nullptr;
	bool bake = bake_into_scene && Engine::get_singleton()->is_editor_hint();
	if (bake) {
		root = get_tree()->get_edited_scene_root();
		bake = (root != nullptr);
	}
	if (bake) container->set_owner(root);

	Map<ScatterItem2D *, Vector<ScatterItem2D::VariantData> > variants_cache;

	List<Variant> bkeys;
	buckets.get_key_list(&bkeys);
	int n = 0;
	for (const List<Variant>::Element *E = bkeys.front(); E; E = E->next()) {
		Dictionary bk = buckets[E->get()];
		Object *item_obj = bk["item"];
		ScatterItem2D *item = Object::cast_to<ScatterItem2D>(item_obj);
		if (!item) continue;
		Array xforms = bk["xforms"];
		int variant_idx = (int)bk["variant_idx"];

		if (!variants_cache.has(item)) {
			variants_cache[item] = item->build_variants();
		}
		const Vector<ScatterItem2D::VariantData> &all_v = variants_cache[item];
		ScatterItem2D::VariantData vd;
		if (variant_idx >= 0 && variant_idx < all_v.size()) vd = all_v[variant_idx];

		// with y-sort every instance must be a direct child of the YSort container
		Node2D *chunk = container;
		if (!y_sort_children) {
			chunk = memnew(Node2D());
			chunk->set_name(String(item->get_name()) + "_" + String::num_int64(n));
			container->add_child(chunk);
			if (bake) chunk->set_owner(root);
		}

		Transform2D base_xf;
		if (vd.scene.is_null() && vd.texture.is_valid()) base_xf = item->base_transform();

		Ref<Shape2D> shape;
		Transform2D col_off;
		if (vd.scene.is_null() && vd.texture.is_valid() && item->is_add_collision() && vd.has_col) {
			shape = item->make_collision_shape(vd);
			col_off = Transform2D(Math::deg2rad(item->get_texture_rotation_degrees()), vd.col_center);
		}

		// MultiMesh path (not used together with y-sort)
		if (!y_sort_children && vd.scene.is_null() && vd.texture.is_valid() && item->is_use_multimesh()) {
			Ref<MultiMesh> mm = memnew(MultiMesh());
			mm->set_transform_format(MultiMesh::TRANSFORM_2D);
			mm->set_instance_count(xforms.size());
			Ref<QuadMesh> quad = memnew(QuadMesh());
			quad->set_size(vd.texture->get_size());
			mm->set_mesh(quad);
			// QuadMesh is Y-up, canvas is Y-down: flip it back
			Transform2D flip_y(1, 0, 0, -1, 0, 0);
			for (int i = 0; i < xforms.size(); i++) {
				Transform2D t = xforms[i];
				mm->set_instance_transform_2d(i, t * base_xf * flip_y);
			}
			MultiMeshInstance2D *mmi = memnew(MultiMeshInstance2D());
			mmi->set_name("mm");
			mmi->set_multimesh(mm);
			mmi->set_texture(vd.texture);
			chunk->add_child(mmi);
			item->apply_settings(mmi);
			mmi->set_z_index(item->get_z_index());
			if (bake) mmi->set_owner(root);

			if (shape.is_valid()) {
				for (int i = 0; i < xforms.size(); i++) {
					Transform2D xf = xforms[i];
					StaticBody2D *body = memnew(StaticBody2D());
					body->set_transform(xf);
					CollisionShape2D *cs = memnew(CollisionShape2D());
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
			Transform2D xf = xforms[i];
			Node2D *inst = nullptr;
			Vector<Node *> extra_nodes;
			bool body_mode = false;

			if (vd.scene.is_valid()) {
				Node *inst_node = vd.scene->instance();
				inst = Object::cast_to<Node2D>(inst_node);
				if (!inst) {
					if (inst_node) memdelete(inst_node);
					continue;
				}
			} else if (vd.texture.is_valid()) {
				Sprite *sp = memnew(Sprite());
				sp->set_texture(vd.texture);
				if (shape.is_valid()) {
					StaticBody2D *body = memnew(StaticBody2D());
					sp->set_transform(base_xf);
					CollisionShape2D *cs = memnew(CollisionShape2D());
					cs->set_shape(shape);
					cs->set_transform(col_off);
					body->add_child(sp);
					body->add_child(cs);
					inst = body;
					extra_nodes.push_back(sp);
					extra_nodes.push_back(cs);
					body_mode = true;
				} else {
					inst = sp;
				}
			}
			if (!inst) continue;

			chunk->add_child(inst);
			inst->set_transform(body_mode ? xf : (xf * base_xf));
			item->apply_settings(inst);
			inst->set_z_index(item->get_z_index());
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
void Scatter2D::build() {
	clear_generated();
	Dictionary buckets = _run_placement(true);
	if (buckets.empty()) return;
	_spawn_chunks(buckets);
}

void Scatter2D::clear_generated() {
	Node *old = get_node_or_null(NodePath(GENERATED_NAME_2D));
	if (old) {
		remove_child(old);
		memdelete(old);
	}
}

// =====================================================================
// seed search
struct Scatter2DSeedResult {
	int seed;
	int cost;
	int near_c;
	int total;
};
struct Scatter2DSeedCmp {
	bool operator()(const Scatter2DSeedResult &a, const Scatter2DSeedResult &b) const {
		if (a.cost != b.cost) return a.cost < b.cost;
		return a.total > b.total;
	}
};

void Scatter2D::search_best_seed() {
	Node2D *node = nullptr;
	if (!seed_check_node.is_empty()) {
		node = Object::cast_to<Node2D>(get_node_or_null(seed_check_node));
	}
	if (!node) {
		WARN_PRINT("Scatter2D: set seed_check_node to a Node2D (Player or Position2D) first.");
		return;
	}
	Vector2 center = get_global_transform().affine_inverse().xform(node->get_global_position());

	int keep_seed = seed_value;
	Vector<Scatter2DSeedResult> results;
	for (int sd = seed_from; sd <= seed_to; sd++) {
		seed_value = sd;
		Dictionary buckets = _run_placement(false);
		int cost = 0, inst = 0, total = 0;
		List<Variant> bkeys;
		buckets.get_key_list(&bkeys);
		for (const List<Variant>::Element *E = bkeys.front(); E; E = E->next()) {
			Dictionary bk = buckets[E->get()];
			Array xforms = bk["xforms"];
			int bk_cost = bk["cost"];
			for (int i = 0; i < xforms.size(); i++) {
				Transform2D t = xforms[i];
				total++;
				if (t.elements[2].distance_to(center) <= seed_check_radius) {
					cost += bk_cost;
					inst++;
				}
			}
		}
		Scatter2DSeedResult r;
		r.seed = sd;
		r.cost = cost;
		r.near_c = inst;
		r.total = total;
		results.push_back(r);
	}
	seed_value = keep_seed;
	if (results.empty()) return;

	SortArray<Scatter2DSeedResult, Scatter2DSeedCmp> sorter;
	sorter.sort(results.ptrw(), results.size());

	print_line("---------- Scatter2D: Best Seeds ----------");
	for (int i = 0; i < int(MIN(5, results.size())); i++) {
		const Scatter2DSeedResult &r = results[i];
		print_line(String("Seed ") + String::num_int64(r.seed) +
				": cost ~" + String::num_int64(r.cost) + ", " +
				String::num_int64(r.near_c) + " near (" +
				String::num_int64(r.total) + " total)");
	}
	const Scatter2DSeedResult &worst = results[results.size() - 1];
	print_line(String("Worst Seed ") + String::num_int64(worst.seed) +
			": cost ~" + String::num_int64(worst.cost));
	seed_value = results[0].seed;
	print_line(String("seed_value set to ") + String::num_int64(seed_value) + ". Press Generate to apply.");
}

// =====================================================================
// constructor
Scatter2D::Scatter2D() {
	area_shape = RECT;
	area_size = Vector2(1024, 1024);
	area_radius = 512.0;

	use_physics = false;
	ground_mask = 1;
	require_ground = true;
	avoid_other_bodies = true;
	blocker_mask = 1048575;
	y_sort_children = false;

	floor_name = Array();
	floor_name.push_back(String("floor"));

	seed_value = 1;
	seed_from = 1;
	seed_to = 30;
	seed_check_radius = 300.0;
	chunk_size = 512.0;

	bake_into_scene = true;
	generate_at_runtime = false;
	hide_preview = false;

	_build_pending = false;
}
