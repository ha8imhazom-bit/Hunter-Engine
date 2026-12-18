#ifndef SCATTER_2D_H
#define SCATTER_2D_H

#include "scene/2d/node_2d.h"
#include "scene/resources/texture.h"
#include "scene/resources/circle_shape_2d.h"
#include "core/math/random_number_generator.h"
#include "core/map.h"
#include "core/image.h"
#include "core/rid.h"
#include "core/set.h"
#include "scatter_item_2d.h"
#include "scatter_exclude_2d.h"

class Physics2DDirectSpaceState;

class Scatter2D : public Node2D {
	GDCLASS(Scatter2D, Node2D);

public:
	enum AreaShape { RECT, CIRCLE };

	struct GridEntry {
		real_t x, y, r;
		int idx;
	};

private:
	AreaShape area_shape;
	Vector2 area_size;
	real_t area_radius;
	Ref<Texture> density_mask;

	bool use_physics;
	int ground_mask;
	Array floor_name;
	bool require_ground;
	bool avoid_other_bodies;
	int blocker_mask;
	bool y_sort_children;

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
	bool _build_pending;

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
	Vector<Vector2> _grid_points(ScatterItem2D *item, RandomNumberGenerator *rng) const;
	real_t _mask_value(const Ref<Image> &img, const Vector2 &p) const;

	static Vector2 _cell_key(real_t x, real_t y);
	void _register_pos(real_t x, real_t y, real_t r, int idx);
	bool _is_free(real_t x, real_t y, real_t r, real_t extra, int idx, bool avoid_others, int reach);

	Dictionary _run_placement(bool verbose);
	int _place_item(ScatterItem2D *item, int idx, Physics2DDirectSpaceState *space,
			const Vector<ScatterExclude2D *> &excludes, const Ref<Image> &mask_img, int reach_cells,
			Dictionary &buckets);
	Transform2D _make_transform(ScatterItem2D *item, RandomNumberGenerator *rng, const Vector2 &p) const;

	bool _is_floor(Object *collider, const Array &keys) const;
	bool _physics_ok(Physics2DDirectSpaceState *space, const Vector2 &wpos, const Array &keys, const Ref<CircleShape2D> &probe) const;

	void _spawn_chunks(Dictionary &buckets);
	Array _new_variant_bag(int n, int last, RandomNumberGenerator *rng);

protected:
	static void _bind_methods();
	void _notification(int p_what);

public:
	void build();
	void clear_generated();
	void search_best_seed();

	void set_density_mask(const Ref<Texture> &v) { density_mask = v; }
	Ref<Texture> get_density_mask() const { return density_mask; }
	void set_use_physics(bool v) { use_physics = v; }
	bool is_use_physics() const { return use_physics; }
	void set_ground_mask(int v) { ground_mask = v; }
	int get_ground_mask() const { return ground_mask; }
	void set_floor_name(const Array &v) { floor_name = v; }
	Array get_floor_name() const { return floor_name; }
	void set_require_ground(bool v) { require_ground = v; }
	bool is_require_ground() const { return require_ground; }
	void set_avoid_other_bodies(bool v) { avoid_other_bodies = v; }
	bool is_avoid_other_bodies() const { return avoid_other_bodies; }
	void set_blocker_mask(int v) { blocker_mask = v; }
	int get_blocker_mask() const { return blocker_mask; }
	void set_y_sort_children(bool v) { y_sort_children = v; }
	bool is_y_sort_children() const { return y_sort_children; }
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

	Scatter2D();
};

VARIANT_ENUM_CAST(Scatter2D::AreaShape);
#endif
