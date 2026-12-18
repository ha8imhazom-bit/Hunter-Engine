#ifndef LINE_SCATTER_H
#define LINE_SCATTER_H

#include "core/math/random_number_generator.h"
#include "line_scatter_piece.h"
#include "scene/3d/immediate_geometry.h"
#include "scene/3d/spatial.h"

class PhysicsDirectSpaceState;

// Places models along a line (straight / square / circle).
// Usage: add LineScatter, add LineScatterPiece children (scene or mesh),
// optionally add Position3D children to define the line, then tick "generate".
class LineScatter : public Spatial {
	GDCLASS(LineScatter, Spatial);

public:
	enum LineShape { SHAPE_LINE,
		SHAPE_SQUARE,
		SHAPE_CIRCLE };
	enum FitMode { FIT_BY_LENGTH,
		FIT_FIXED_SPACING,
		FIT_EVEN_COUNT };

	struct PathData {
		Vector<Vector3> pts;
		Vector<real_t> cum;
		real_t len = 0.0;
		bool closed = false;
	};
	struct Sample {
		Vector3 pos;
		Vector3 dir;
	};
	struct PlanEntry {
		LineScatterPiece *piece = nullptr;
		real_t s = 0.0; // centre of the piece along the line
	};
	struct Placed {
		Transform xf;
		bool ground = true;
	};
	struct Bucket {
		LineScatterPiece *piece = nullptr;
		Vector<Transform> xforms;
	};

private:
	LineShape shape;
	Vector3 line_vector;
	Vector2 square_size;
	real_t circle_radius;

	FitMode fit_mode;
	int count;
	real_t spacing;
	bool stretch_to_fit;
	bool extend_line_to_fit_count;
	real_t side_jitter;
	int seed_value;

	int ground_mask;
	bool use_raycast;
	real_t ray_up;
	real_t ray_down;
	String floor_name;
	bool require_floor;
	bool cast_from_below;

	real_t chunk_size;
	bool bake_into_scene;
	bool generate_at_runtime;
	bool hide_preview;

	ImmediateGeometry *_debug;
	bool _build_pending;

	// editor preview change detection
	LineShape _sig_shape;
	Vector3 _sig_line_vector;
	Vector2 _sig_square_size;
	real_t _sig_radius;
	Vector<Vector3> _sig_pts;
	bool _sig_valid;

	void _set_generate_toggle(bool v);
	bool _get_generate_toggle() const { return false; }
	void _set_clear_toggle(bool v);
	bool _get_clear_toggle() const { return false; }
	void _set_hide_preview_ui(bool v);
	bool _get_hide_preview_ui() const { return hide_preview; }

	// pieces
	void _gather_pieces(Vector<LineScatterPiece *> &pool, LineScatterPiece *&start_p, LineScatterPiece *&end_p);
	LineScatterPiece *_pick(const Vector<LineScatterPiece *> &list, RandomNumberGenerator *rng) const;

	// path
	Vector<Vector3> _marker_points() const;
	PathData _make_path() const;
	Sample _sample(const PathData &path, real_t s) const;
	void _redraw_preview();
	void _check_preview_changed();

	// plan
	Vector<PlanEntry> _make_plan(const Vector<LineScatterPiece *> &pool, LineScatterPiece *start_p, LineScatterPiece *end_p,
			const PathData &path, RandomNumberGenerator *rng) const;
	Vector<PlanEntry> _plan_by_length(const Vector<LineScatterPiece *> &pool, LineScatterPiece *start_p, LineScatterPiece *end_p,
			real_t total, bool unbounded, RandomNumberGenerator *rng) const;

	// placement
	Placed _place(LineScatterPiece *piece, real_t s, const PathData &path, PhysicsDirectSpaceState *space, RandomNumberGenerator *rng);
	bool _find_surface(PhysicsDirectSpaceState *space, const Vector3 &wpos, Vector3 &r_pos, Vector3 &r_normal);
	bool _walk_ray(PhysicsDirectSpaceState *space, const Vector3 &from, const Vector3 &to, Vector3 &r_pos, Vector3 &r_normal);
	bool _matches(Object *collider) const;

	void _spawn(const Vector<Bucket> &buckets);

protected:
	static void _bind_methods();
	void _notification(int p_what);
	String get_configuration_warning() const;

public:
	void build();
	void clear_generated();

	void set_shape(LineShape v) { shape = v; }
	LineShape get_shape() const { return shape; }
	void set_line_vector(const Vector3 &v) { line_vector = v; }
	Vector3 get_line_vector() const { return line_vector; }
	void set_square_size(const Vector2 &v) { square_size = v; }
	Vector2 get_square_size() const { return square_size; }
	void set_circle_radius(real_t v) { circle_radius = v; }
	real_t get_circle_radius() const { return circle_radius; }

	void set_fit_mode(FitMode v) { fit_mode = v; }
	FitMode get_fit_mode() const { return fit_mode; }
	void set_count(int v) { count = v; }
	int get_count() const { return count; }
	void set_spacing(real_t v) { spacing = v; }
	real_t get_spacing() const { return spacing; }
	void set_stretch_to_fit(bool v) { stretch_to_fit = v; }
	bool is_stretch_to_fit() const { return stretch_to_fit; }
	void set_extend_line_to_fit_count(bool v) { extend_line_to_fit_count = v; }
	bool is_extend_line_to_fit_count() const { return extend_line_to_fit_count; }
	void set_side_jitter(real_t v) { side_jitter = v; }
	real_t get_side_jitter() const { return side_jitter; }
	void set_seed_value(int v) { seed_value = v; }
	int get_seed_value() const { return seed_value; }

	void set_ground_mask(int v) { ground_mask = v; }
	int get_ground_mask() const { return ground_mask; }
	void set_use_raycast(bool v) { use_raycast = v; }
	bool is_use_raycast() const { return use_raycast; }
	void set_ray_up(real_t v) { ray_up = v; }
	real_t get_ray_up() const { return ray_up; }
	void set_ray_down(real_t v) { ray_down = v; }
	real_t get_ray_down() const { return ray_down; }
	void set_floor_name(const String &v) { floor_name = v; }
	String get_floor_name() const { return floor_name; }
	void set_require_floor(bool v) { require_floor = v; }
	bool is_require_floor() const { return require_floor; }
	void set_cast_from_below(bool v) { cast_from_below = v; }
	bool is_cast_from_below() const { return cast_from_below; }

	void set_chunk_size(real_t v) { chunk_size = v; }
	real_t get_chunk_size() const { return chunk_size; }
	void set_bake_into_scene(bool v) { bake_into_scene = v; }
	bool is_bake_into_scene() const { return bake_into_scene; }
	void set_generate_at_runtime(bool v) { generate_at_runtime = v; }
	bool is_generate_at_runtime() const { return generate_at_runtime; }

	LineScatter();
};

VARIANT_ENUM_CAST(LineScatter::LineShape);
VARIANT_ENUM_CAST(LineScatter::FitMode);
#endif
