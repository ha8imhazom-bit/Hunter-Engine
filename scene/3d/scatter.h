#ifndef SCATTER_H
#define SCATTER_H

#include "scene/3d/spatial.h"
#include "scene/3d/immediate_geometry.h"
#include "scene/resources/texture.h"
#include "core/math/random_number_generator.h"
#include "core/map.h"
#include "core/image.h"
#include "core/rid.h"
#include "core/set.h"
#include "scatter_item.h"
#include "scatter_exclude.h"

class PhysicsDirectSpaceState;

class Scatter : public Spatial {
	GDCLASS(Scatter, Spatial);

public:
	enum AreaShape { RECT, CIRCLE };

	struct GridEntry {
		real_t x, z, r;
		int idx;
	};

private:
	AreaShape area_shape;
	Vector2 area_size;
	real_t area_radius;
	Ref<Texture> density_mask;

	int ground_mask;
	bool use_raycast;
	real_t ray_up;
	real_t ray_down;
	Array floor_name;
	bool require_floor;
	bool cast_from_below;
	bool avoid_other_bodies;
	int blocker_mask;

	int seed_value;
	int seed_from;
	int seed_to;
	NodePath seed_check_node;
	real_t seed_check_radius;
	real_t chunk_size;

	bool bake_into_scene;
	bool generate_at_runtime;
	bool hide_preview;

	Map<Vector2, Vector<GridEntry> > _grid;
	ImmediateGeometry *_debug;
	bool _build_pending;

	void _redraw_debug();
	void _set_area_shape_int(int v);
	int _get_area_shape_int() const { return (int)area_shape; }
	void _set_area_size_ui(const Vector2 &v);
	Vector2 _get_area_size_ui() const { return area_size; }
	void _set_area_radius_ui(real_t v);
	real_t _get_area_radius_ui() const { return area_radius; }
	void _set_generate_toggle(bool v);
	bool _get_generate_toggle() const { return false; }
	void _set_clear_toggle(bool v);
	bool _get_clear_toggle() const { return false; }
	void _set_hide_preview_ui(bool v);
	bool _get_hide_preview_ui() const { return hide_preview; }
	void _set_search_seeds_toggle(bool v);
	bool _get_search_seeds_toggle() const { return false; }

	Vector2 _extent() const;
	bool _in_area(const Vector2 &p) const;
	Vector2 _random_area_point(RandomNumberGenerator *rng) const;
	Vector<Vector2> _grid_points(ScatterItem *item, RandomNumberGenerator *rng) const;
	real_t _mask_value(const Ref<Image> &img, const Vector2 &p) const;

	static Vector2 _cell_key(real_t x, real_t z);
	void _register_pos(real_t x, real_t z, real_t r, int idx);
	bool _is_free(real_t x, real_t z, real_t r, real_t extra, int idx, bool avoid_others, int reach);

	Dictionary _run_placement(bool verbose);
	int _place_item(ScatterItem *item, int idx, PhysicsDirectSpaceState *space,
					const Vector<ScatterExclude *> &excludes, const Ref<Image> &mask_img, int reach_cells,
				 Dictionary &buckets);
	Transform _make_transform(ScatterItem *item, RandomNumberGenerator *rng, const Vector3 &wpos, const Vector3 &normal, const AABB &aabb) const;
	real_t _lowest_y(const Basis &b, const AABB &aabb) const;

	Dictionary _find_surface(PhysicsDirectSpaceState *space, const Vector3 &wpos, const Array &keys);
	int _ray_mask() const;
	Dictionary _walk_ray(PhysicsDirectSpaceState *space, const Vector3 &from, const Vector3 &to, const Array &keys, bool from_top);
	bool _blocked_nearby(PhysicsDirectSpaceState *space, const Vector3 &wpos, real_t radius, const Array &keys);
	bool _matches(Object *collider, const Array &keys);

	void _spawn_chunks(Dictionary &buckets);
	Array _new_variant_bag(int n, int last, RandomNumberGenerator *rng);

protected:
	static void _bind_methods();
	void _notification(int p_what);

public:
	void build();
	void clear_generated();
	void search_best_seed();

	// setters / getters (inline)
	void set_density_mask(const Ref<Texture> &v) { density_mask = v; }
	Ref<Texture> get_density_mask() const { return density_mask; }
	void set_ground_mask(int v) { ground_mask = v; }
	int get_ground_mask() const { return ground_mask; }
	void set_use_raycast(bool v) { use_raycast = v; }
	bool is_use_raycast() const { return use_raycast; }
	void set_ray_up(real_t v) { ray_up = v; }
	real_t get_ray_up() const { return ray_up; }
	void set_ray_down(real_t v) { ray_down = v; }
	real_t get_ray_down() const { return ray_down; }
	void set_floor_name(const Array &v) { floor_name = v; }
	Array get_floor_name() const { return floor_name; }
	void set_require_floor(bool v) { require_floor = v; }
	bool is_require_floor() const { return require_floor; }
	void set_cast_from_below(bool v) { cast_from_below = v; }
	bool is_cast_from_below() const { return cast_from_below; }
	void set_avoid_other_bodies(bool v) { avoid_other_bodies = v; }
	bool is_avoid_other_bodies() const { return avoid_other_bodies; }
	void set_blocker_mask(int v) { blocker_mask = v; }
	int get_blocker_mask() const { return blocker_mask; }
	void set_seed_value(int v) { seed_value = v; }
	int get_seed_value() const { return seed_value; }
	void set_seed_from(int v) { seed_from = v; }
	int get_seed_from() const { return seed_from; }
	void set_seed_to(int v) { seed_to = v; }
	int get_seed_to() const { return seed_to; }
	void set_seed_check_node(const NodePath &v) { seed_check_node = v; }
	NodePath get_seed_check_node() const { return seed_check_node; }
	void set_seed_check_radius(real_t v) { seed_check_radius = v; }
	real_t get_seed_check_radius() const { return seed_check_radius; }
	void set_chunk_size(real_t v) { chunk_size = v; }
	real_t get_chunk_size() const { return chunk_size; }
	void set_bake_into_scene(bool v) { bake_into_scene = v; }
	bool is_bake_into_scene() const { return bake_into_scene; }
	void set_generate_at_runtime(bool v) { generate_at_runtime = v; }
	bool is_generate_at_runtime() const { return generate_at_runtime; }

	Scatter();
};

VARIANT_ENUM_CAST(Scatter::AreaShape);
#endif
