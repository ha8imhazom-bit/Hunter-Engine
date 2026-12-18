#ifndef LINE_SCATTER_2D_H
#define LINE_SCATTER_2D_H

#include "core/math/random_number_generator.h"
#include "line_scatter_piece_2d.h"
#include "scene/2d/node_2d.h"

// Places sprites / scenes along a line (straight / square / circle) in 2D.
// Usage: add LineScatter2D, add LineScatterPiece2D children (scene or texture),
// optionally add Position2D children to define the line, then tick "generate".
class LineScatter2D : public Node2D {
	GDCLASS(LineScatter2D, Node2D);

public:
	enum LineShape { SHAPE_LINE,
		SHAPE_SQUARE,
		SHAPE_CIRCLE };
	enum FitMode { FIT_BY_LENGTH,
		FIT_FIXED_SPACING,
		FIT_EVEN_COUNT };

	struct PathData {
		Vector<Vector2> pts;
		Vector<real_t> cum;
		real_t len = 0.0;
		bool closed = false;
	};
	struct Sample {
		Vector2 pos;
		Vector2 dir;
	};
	struct PlanEntry {
		LineScatterPiece2D *piece = nullptr;
		real_t s = 0.0; // centre of the piece along the line
	};
	struct Bucket {
		LineScatterPiece2D *piece = nullptr;
		Vector<Transform2D> xforms;
	};

private:
	LineShape shape;
	Vector2 line_vector;
	Vector2 square_size;
	real_t circle_radius;

	FitMode fit_mode;
	int count;
	real_t spacing;
	bool stretch_to_fit;
	bool extend_line_to_fit_count;
	real_t side_jitter;
	int seed_value;

	bool y_sort_children;
	real_t chunk_size;
	bool bake_into_scene;
	bool generate_at_runtime;
	bool hide_preview;

	bool _build_pending;

	// editor preview change detection
	LineShape _sig_shape;
	Vector2 _sig_line_vector;
	Vector2 _sig_square_size;
	real_t _sig_radius;
	Vector<Vector2> _sig_pts;
	bool _sig_valid;

	void _set_generate_toggle(bool v);
	bool _get_generate_toggle() const { return false; }
	void _set_clear_toggle(bool v);
	bool _get_clear_toggle() const { return false; }
	void _set_hide_preview_ui(bool v);
	bool _get_hide_preview_ui() const { return hide_preview; }

	void _gather_pieces(Vector<LineScatterPiece2D *> &pool, LineScatterPiece2D *&start_p, LineScatterPiece2D *&end_p);
	LineScatterPiece2D *_pick(const Vector<LineScatterPiece2D *> &list, RandomNumberGenerator *rng) const;

	Vector<Vector2> _marker_points() const;
	PathData _make_path() const;
	Sample _sample(const PathData &path, real_t s) const;
	void _check_preview_changed();

	Vector<PlanEntry> _make_plan(const Vector<LineScatterPiece2D *> &pool, LineScatterPiece2D *start_p, LineScatterPiece2D *end_p,
			const PathData &path, RandomNumberGenerator *rng) const;
	Vector<PlanEntry> _plan_by_length(const Vector<LineScatterPiece2D *> &pool, LineScatterPiece2D *start_p, LineScatterPiece2D *end_p,
			real_t total, bool unbounded, RandomNumberGenerator *rng) const;

	Transform2D _place(LineScatterPiece2D *piece, real_t s, const PathData &path, RandomNumberGenerator *rng) const;
	void _spawn(const Vector<Bucket> &buckets);

protected:
	static void _bind_methods();
	void _notification(int p_what);
	String get_configuration_warning() const;

public:
	void build();
	void clear_generated();

	void set_shape(LineShape v) {
		shape = v;
		update();
	}
	LineShape get_shape() const { return shape; }
	void set_line_vector(const Vector2 &v) {
		line_vector = v;
		update();
	}
	Vector2 get_line_vector() const { return line_vector; }
	void set_square_size(const Vector2 &v) {
		square_size = v;
		update();
	}
	Vector2 get_square_size() const { return square_size; }
	void set_circle_radius(real_t v) {
		circle_radius = v;
		update();
	}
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

	void set_y_sort_children(bool v) { y_sort_children = v; }
	bool is_y_sort_children() const { return y_sort_children; }
	void set_chunk_size(real_t v) { chunk_size = v; }
	real_t get_chunk_size() const { return chunk_size; }
	void set_bake_into_scene(bool v) { bake_into_scene = v; }
	bool is_bake_into_scene() const { return bake_into_scene; }
	void set_generate_at_runtime(bool v) { generate_at_runtime = v; }
	bool is_generate_at_runtime() const { return generate_at_runtime; }

	LineScatter2D();
};

VARIANT_ENUM_CAST(LineScatter2D::LineShape);
VARIANT_ENUM_CAST(LineScatter2D::FitMode);
#endif
