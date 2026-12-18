#include "line_scatter_2d.h"
#include "core/engine.h"
#include "core/math/math_funcs.h"
#include "scene/2d/collision_shape_2d.h"
#include "scene/2d/multimesh_instance_2d.h"
#include "scene/2d/physics_body_2d.h"
#include "scene/2d/position_2d.h"
#include "scene/2d/sprite.h"
#include "scene/2d/y_sort.h"
#include "scene/main/scene_tree.h"
#include "scene/resources/multimesh.h"
#include "scene/resources/primitive_meshes.h"

static const char *LS2D_GENERATED = "_generated";

// =====================================================================
void LineScatter2D::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_shape", "v"), &LineScatter2D::set_shape);
	ClassDB::bind_method(D_METHOD("get_shape"), &LineScatter2D::get_shape);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "shape", PROPERTY_HINT_ENUM, "Line,Square,Circle"), "set_shape", "get_shape");

	ClassDB::bind_method(D_METHOD("set_line_vector", "v"), &LineScatter2D::set_line_vector);
	ClassDB::bind_method(D_METHOD("get_line_vector"), &LineScatter2D::get_line_vector);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "line_vector"), "set_line_vector", "get_line_vector");

	ClassDB::bind_method(D_METHOD("set_square_size", "v"), &LineScatter2D::set_square_size);
	ClassDB::bind_method(D_METHOD("get_square_size"), &LineScatter2D::get_square_size);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "square_size"), "set_square_size", "get_square_size");

	ClassDB::bind_method(D_METHOD("set_circle_radius", "v"), &LineScatter2D::set_circle_radius);
	ClassDB::bind_method(D_METHOD("get_circle_radius"), &LineScatter2D::get_circle_radius);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "circle_radius"), "set_circle_radius", "get_circle_radius");

	ClassDB::bind_method(D_METHOD("set_fit_mode", "v"), &LineScatter2D::set_fit_mode);
	ClassDB::bind_method(D_METHOD("get_fit_mode"), &LineScatter2D::get_fit_mode);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "fit_mode", PROPERTY_HINT_ENUM, "ByLength,FixedSpacing,EvenCount"), "set_fit_mode", "get_fit_mode");

	ClassDB::bind_method(D_METHOD("set_count", "v"), &LineScatter2D::set_count);
	ClassDB::bind_method(D_METHOD("get_count"), &LineScatter2D::get_count);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "count"), "set_count", "get_count");

	ClassDB::bind_method(D_METHOD("set_spacing", "v"), &LineScatter2D::set_spacing);
	ClassDB::bind_method(D_METHOD("get_spacing"), &LineScatter2D::get_spacing);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "spacing"), "set_spacing", "get_spacing");

	ClassDB::bind_method(D_METHOD("set_stretch_to_fit", "v"), &LineScatter2D::set_stretch_to_fit);
	ClassDB::bind_method(D_METHOD("is_stretch_to_fit"), &LineScatter2D::is_stretch_to_fit);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "stretch_to_fit"), "set_stretch_to_fit", "is_stretch_to_fit");

	ClassDB::bind_method(D_METHOD("set_extend_line_to_fit_count", "v"), &LineScatter2D::set_extend_line_to_fit_count);
	ClassDB::bind_method(D_METHOD("is_extend_line_to_fit_count"), &LineScatter2D::is_extend_line_to_fit_count);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "extend_line_to_fit_count"), "set_extend_line_to_fit_count", "is_extend_line_to_fit_count");

	ClassDB::bind_method(D_METHOD("set_side_jitter", "v"), &LineScatter2D::set_side_jitter);
	ClassDB::bind_method(D_METHOD("get_side_jitter"), &LineScatter2D::get_side_jitter);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "side_jitter"), "set_side_jitter", "get_side_jitter");

	ClassDB::bind_method(D_METHOD("set_seed_value", "v"), &LineScatter2D::set_seed_value);
	ClassDB::bind_method(D_METHOD("get_seed_value"), &LineScatter2D::get_seed_value);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "seed_value"), "set_seed_value", "get_seed_value");

	ClassDB::bind_method(D_METHOD("set_y_sort_children", "v"), &LineScatter2D::set_y_sort_children);
	ClassDB::bind_method(D_METHOD("is_y_sort_children"), &LineScatter2D::is_y_sort_children);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "y_sort_children"), "set_y_sort_children", "is_y_sort_children");

	ClassDB::bind_method(D_METHOD("set_chunk_size", "v"), &LineScatter2D::set_chunk_size);
	ClassDB::bind_method(D_METHOD("get_chunk_size"), &LineScatter2D::get_chunk_size);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "chunk_size"), "set_chunk_size", "get_chunk_size");

	ClassDB::bind_method(D_METHOD("set_bake_into_scene", "v"), &LineScatter2D::set_bake_into_scene);
	ClassDB::bind_method(D_METHOD("is_bake_into_scene"), &LineScatter2D::is_bake_into_scene);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "bake_into_scene"), "set_bake_into_scene", "is_bake_into_scene");

	ClassDB::bind_method(D_METHOD("set_generate_at_runtime", "v"), &LineScatter2D::set_generate_at_runtime);
	ClassDB::bind_method(D_METHOD("is_generate_at_runtime"), &LineScatter2D::is_generate_at_runtime);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "generate_at_runtime"), "set_generate_at_runtime", "is_generate_at_runtime");

	ClassDB::bind_method(D_METHOD("set_generate_toggle", "v"), &LineScatter2D::_set_generate_toggle);
	ClassDB::bind_method(D_METHOD("get_generate_toggle"), &LineScatter2D::_get_generate_toggle);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "generate"), "set_generate_toggle", "get_generate_toggle");

	ClassDB::bind_method(D_METHOD("set_clear_toggle", "v"), &LineScatter2D::_set_clear_toggle);
	ClassDB::bind_method(D_METHOD("get_clear_toggle"), &LineScatter2D::_get_clear_toggle);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "clear"), "set_clear_toggle", "get_clear_toggle");

	ClassDB::bind_method(D_METHOD("set_hide_preview_ui", "v"), &LineScatter2D::_set_hide_preview_ui);
	ClassDB::bind_method(D_METHOD("get_hide_preview_ui"), &LineScatter2D::_get_hide_preview_ui);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "hide_preview"), "set_hide_preview_ui", "get_hide_preview_ui");

	ClassDB::bind_method(D_METHOD("build"), &LineScatter2D::build);
	ClassDB::bind_method(D_METHOD("clear_generated"), &LineScatter2D::clear_generated);
}

// =====================================================================
void LineScatter2D::_set_generate_toggle(bool v) {
	if (v && Engine::get_singleton()->is_editor_hint() && is_inside_tree()) build();
}
void LineScatter2D::_set_clear_toggle(bool v) {
	if (v && Engine::get_singleton()->is_editor_hint() && is_inside_tree()) clear_generated();
}
void LineScatter2D::_set_hide_preview_ui(bool v) {
	hide_preview = v;
	update();
}

void LineScatter2D::_notification(int p_what) {
	if (p_what == NOTIFICATION_READY) {
		if (Engine::get_singleton()->is_editor_hint()) {
			set_process(true);
			update();
		} else if (generate_at_runtime || get_node_or_null(NodePath(LS2D_GENERATED)) == nullptr) {
			// wait for the first physics frame so the colliders exist in the physics space
			_build_pending = true;
			set_physics_process(true);
		}
	} else if (p_what == NOTIFICATION_PROCESS) {
		if (Engine::get_singleton()->is_editor_hint()) _check_preview_changed();
	} else if (p_what == NOTIFICATION_PHYSICS_PROCESS) {
		if (_build_pending) {
			_build_pending = false;
			set_physics_process(false);
			build();
		}
	} else if (p_what == NOTIFICATION_DRAW) {
		// editor preview of the line
		if (!Engine::get_singleton()->is_editor_hint() || hide_preview) return;
		PathData path = _make_path();
		if (path.pts.size() >= 2) {
			draw_polyline(path.pts, Color(1.0, 0.6, 0.1), 2.0);
		}
		for (int i = 0; i < path.pts.size(); i++) {
			draw_circle(path.pts[i], 4.0, Color(1.0, 0.6, 0.1));
		}
	}
}

String LineScatter2D::get_configuration_warning() const {
	for (int i = 0; i < get_child_count(); i++) {
		if (Object::cast_to<LineScatterPiece2D>(get_child(i))) return "";
	}
	return "Add LineScatterPiece2D as a child (one or more).";
}

// =====================================================================
// pieces
void LineScatter2D::_gather_pieces(Vector<LineScatterPiece2D *> &pool, LineScatterPiece2D *&start_p, LineScatterPiece2D *&end_p) {
	for (int i = 0; i < get_child_count(); i++) {
		LineScatterPiece2D *p = Object::cast_to<LineScatterPiece2D>(get_child(i));
		if (!p) continue;
		if (!p->is_enabled()) continue;
		if (!p->prepare()) continue;
		if (p->get_is_start_piece() || p->get_is_end_piece()) {
			if (p->get_is_start_piece()) {
				if (start_p == nullptr) {
					start_p = p;
				} else {
					WARN_PRINT(String("LineScatter2D: more than one Start piece, '") + String(p->get_name()) + "' ignored as Start.");
				}
			}
			if (p->get_is_end_piece()) {
				if (end_p == nullptr) {
					end_p = p;
				} else {
					WARN_PRINT(String("LineScatter2D: more than one End piece, '") + String(p->get_name()) + "' ignored as End.");
				}
			}
		} else {
			pool.push_back(p);
		}
	}
}

LineScatterPiece2D *LineScatter2D::_pick(const Vector<LineScatterPiece2D *> &list, RandomNumberGenerator *rng) const {
	real_t total = 0.0;
	for (int i = 0; i < list.size(); i++) total += MAX(list[i]->get_weight(), 0.0);
	if (total <= 0.0) return list[rng->randi() % list.size()];
	real_t r = rng->randf() * total;
	for (int i = 0; i < list.size(); i++) {
		r -= MAX(list[i]->get_weight(), 0.0);
		if (r <= 0.0) return list[i];
	}
	return list[list.size() - 1];
}

// =====================================================================
// path
Vector<Vector2> LineScatter2D::_marker_points() const {
	Vector<Vector2> pts;
	for (int i = 0; i < get_child_count(); i++) {
		Position2D *m = Object::cast_to<Position2D>(get_child(i));
		if (m) pts.push_back(m->get_position());
	}
	return pts;
}

LineScatter2D::PathData LineScatter2D::_make_path() const {
	PathData path;
	if (shape == SHAPE_SQUARE) {
		real_t hx = square_size.x * 0.5;
		real_t hy = square_size.y * 0.5;
		path.pts.push_back(Vector2(-hx, -hy));
		path.pts.push_back(Vector2(hx, -hy));
		path.pts.push_back(Vector2(hx, hy));
		path.pts.push_back(Vector2(-hx, hy));
		path.pts.push_back(Vector2(-hx, -hy));
		path.closed = true;
	} else if (shape == SHAPE_CIRCLE) {
		int segs = int(CLAMP(Math::ceil(Math_TAU * circle_radius / 8.0), 24, 512));
		for (int i = 0; i <= segs; i++) {
			real_t a = Math_TAU * real_t(i) / real_t(segs);
			path.pts.push_back(Vector2(Math::cos(a), Math::sin(a)) * circle_radius);
		}
		path.closed = true;
	} else {
		path.pts = _marker_points();
		if (path.pts.size() < 2) {
			path.pts.clear();
			path.pts.push_back(Vector2());
			path.pts.push_back(line_vector);
		}
	}
	path.cum.push_back(0.0);
	for (int i = 1; i < path.pts.size(); i++) {
		path.cum.push_back(path.cum[i - 1] + path.pts[i].distance_to(path.pts[i - 1]));
	}
	path.len = path.cum[path.cum.size() - 1];
	return path;
}

LineScatter2D::Sample LineScatter2D::_sample(const PathData &path, real_t s) const {
	Sample out;
	const Vector<Vector2> &pts = path.pts;
	real_t total = path.len;
	if (s > total && !path.closed && pts.size() >= 2) {
		// past the end of the line: keep going in the direction of the last segment
		Vector2 last = pts[pts.size() - 1];
		Vector2 prev = pts[pts.size() - 2];
		Vector2 ld = (last - prev).normalized();
		out.pos = last + ld * (s - total);
		out.dir = ld;
		return out;
	}
	s = CLAMP(s, 0.0, total);
	int i = 1;
	while (i < pts.size() - 1 && path.cum[i] < s) i++;
	Vector2 a = pts[i - 1];
	Vector2 b = pts[i];
	real_t seg = path.cum[i] - path.cum[i - 1];
	real_t t = 0.0;
	if (seg > 0.0) t = (s - path.cum[i - 1]) / seg;
	out.pos = a.linear_interpolate(b, t);
	out.dir = (b - a).normalized();
	return out;
}

void LineScatter2D::_check_preview_changed() {
	Vector<Vector2> cur = _marker_points();
	bool changed = !_sig_valid || shape != _sig_shape || line_vector != _sig_line_vector ||
			square_size != _sig_square_size || circle_radius != _sig_radius || cur.size() != _sig_pts.size();
	if (!changed) {
		for (int i = 0; i < cur.size(); i++) {
			if (cur[i] != _sig_pts[i]) {
				changed = true;
				break;
			}
		}
	}
	if (!changed) return;
	_sig_valid = true;
	_sig_shape = shape;
	_sig_line_vector = line_vector;
	_sig_square_size = square_size;
	_sig_radius = circle_radius;
	_sig_pts = cur;
	update();
}

// =====================================================================
// plan: which piece and where (s = centre of the piece along the line)
Vector<LineScatter2D::PlanEntry> LineScatter2D::_make_plan(const Vector<LineScatterPiece2D *> &pool, LineScatterPiece2D *start_p,
		LineScatterPiece2D *end_p, const PathData &path, RandomNumberGenerator *rng) const {
	real_t total = path.len;
	bool closed = path.closed;

	// unbounded = the line grows so that all `count` pieces fit (open lines only)
	bool unbounded = count > 0 && extend_line_to_fit_count && !closed;

	if (fit_mode == FIT_BY_LENGTH) {
		return _plan_by_length(pool, start_p, end_p, total, unbounded, rng);
	}

	Vector<real_t> positions;
	if (fit_mode == FIT_FIXED_SPACING) {
		real_t step = MAX(spacing, 1.0);
		if (unbounded) {
			for (int i = 0; i < count; i++) positions.push_back(step * real_t(i));
		} else {
			real_t s = 0.0;
			while (s <= total + 0.0001) {
				if (closed && s >= total - 0.0001 && positions.size() > 0) break;
				positions.push_back(s);
				s += step;
				if (count > 0 && positions.size() >= count) break;
			}
			if (end_p != nullptr && !closed && positions.size() > 1) {
				positions.write[positions.size() - 1] = total;
			}
		}
	} else {
		int n = MAX(count, 1);
		for (int i = 0; i < n; i++) {
			if (closed) {
				positions.push_back(total * real_t(i) / real_t(n));
			} else if (n == 1) {
				positions.push_back(total * 0.5);
			} else {
				positions.push_back(total * real_t(i) / real_t(n - 1));
			}
		}
	}

	Vector<PlanEntry> out;
	int n_pos = positions.size();
	for (int i = 0; i < n_pos; i++) {
		LineScatterPiece2D *p = nullptr;
		if (i == 0 && start_p != nullptr) {
			p = start_p;
		} else if (i == n_pos - 1 && end_p != nullptr) {
			p = end_p;
		} else if (!pool.empty()) {
			p = _pick(pool, rng);
		} else if (start_p != nullptr) {
			p = start_p;
		} else if (end_p != nullptr) {
			p = end_p;
		}
		if (p != nullptr) {
			PlanEntry e;
			e.piece = p;
			e.s = positions[i];
			out.push_back(e);
		}
	}
	return out;
}

Vector<LineScatter2D::PlanEntry> LineScatter2D::_plan_by_length(const Vector<LineScatterPiece2D *> &pool, LineScatterPiece2D *start_p,
		LineScatterPiece2D *end_p, real_t total, bool unbounded, RandomNumberGenerator *rng) const {
	struct Seq {
		LineScatterPiece2D *p;
		real_t a; // start of the piece along the line
	};
	Vector<Seq> seq;
	real_t cursor = 0.0;
	real_t last_end = 0.0;
	real_t end_len = 0.0;
	if (end_p != nullptr) end_len = end_p->piece_length();
	real_t avail = total - end_len;
	if (unbounded) avail = 1000000000.0; // the line grows: no limit
	int reserved = (end_p != nullptr) ? 1 : 0;

	if (start_p != nullptr) {
		real_t sl = start_p->piece_length();
		Seq e;
		e.p = start_p;
		e.a = 0.0;
		seq.push_back(e);
		last_end = sl;
		cursor = sl + start_p->get_gap() + spacing;
	}

	int guard = 0;
	while (guard < 100000) {
		guard++;
		if (count > 0 && seq.size() + reserved >= count) break;
		Vector<LineScatterPiece2D *> fit;
		for (int i = 0; i < pool.size(); i++) {
			if (cursor + pool[i]->piece_length() <= avail + 0.0001) fit.push_back(pool[i]);
		}
		if (fit.empty()) break;
		LineScatterPiece2D *chosen = _pick(fit, rng);
		real_t cl = chosen->piece_length();
		Seq e;
		e.p = chosen;
		e.a = cursor;
		seq.push_back(e);
		last_end = cursor + cl;
		cursor = last_end + chosen->get_gap() + spacing;
	}

	// spread the leftover between the pieces so the line ends exactly
	real_t extra = 0.0;
	if (stretch_to_fit && !unbounded && seq.size() > 0) {
		real_t leftover = avail - last_end;
		int joints = seq.size() - 1;
		if (end_p != nullptr) {
			joints += 1;
		} else {
			leftover = total - last_end;
		}
		if (joints > 0 && leftover > 0.0) extra = leftover / real_t(joints);
	}

	Vector<PlanEntry> out;
	for (int i = 0; i < seq.size(); i++) {
		PlanEntry e;
		e.piece = seq[i].p;
		e.s = seq[i].a + real_t(i) * extra + seq[i].p->piece_length() * 0.5;
		out.push_back(e);
	}
	if (end_p != nullptr) {
		PlanEntry e;
		e.piece = end_p;
		if (unbounded) {
			e.s = cursor + end_len * 0.5; // right after the previous piece
		} else {
			e.s = total - end_len * 0.5; // exactly at the end of the line
		}
		out.push_back(e);
	}
	return out;
}

// =====================================================================
// transform of one piece (relative to this node)
Transform2D LineScatter2D::_place(LineScatterPiece2D *piece, real_t s, const PathData &path, RandomNumberGenerator *rng) const {
	Sample smp = _sample(path, s);
	Vector2 pos = smp.pos;
	Vector2 dir = smp.dir;
	if (dir.length() < 0.0001) dir = Vector2(1, 0);

	if (side_jitter > 0.0) {
		pos += dir.tangent() * rng->randf_range(-side_jitter, side_jitter);
	}

	real_t rot = 0.0;
	if (piece->is_align_to_line()) {
		rot = dir.angle();
		// the sprite's +Y runs along the line: rotate so +Y matches the direction
		if (piece->get_forward_axis() == LineScatterPiece2D::FORWARD_Y) rot -= Math_PI * 0.5;
	}
	return Transform2D(rot, pos);
}

// =====================================================================
// build / clear
void LineScatter2D::build() {
	clear_generated();

	Vector<LineScatterPiece2D *> pool;
	LineScatterPiece2D *start_p = nullptr;
	LineScatterPiece2D *end_p = nullptr;
	_gather_pieces(pool, start_p, end_p);
	if (pool.empty() && start_p == nullptr && end_p == nullptr) {
		WARN_PRINT("LineScatter2D: no valid LineScatterPiece2D (set a scene or a texture on each one).");
		return;
	}

	// print each piece's length (so you can compare it with the real size)
	Vector<LineScatterPiece2D *> shown = pool;
	if (start_p != nullptr) shown.push_back(start_p);
	if (end_p != nullptr && end_p != start_p) shown.push_back(end_p);
	for (int i = 0; i < shown.size(); i++) {
		LineScatterPiece2D *pc = shown[i];
		String axis_name = (pc->get_forward_axis() == LineScatterPiece2D::FORWARD_Y) ? "Y" : "X";
		print_line(String("LineScatter2D: piece '") + String(pc->get_name()) + "' | axis on line = " + axis_name +
				" | length used = " + String::num(pc->piece_length(), 1) + " px");
	}

	PathData path = _make_path();
	real_t total = path.len;
	if (total < 0.01) {
		WARN_PRINT("LineScatter2D: line length is zero.");
		return;
	}

	Ref<RandomNumberGenerator> rng = memnew(RandomNumberGenerator);
	rng->set_seed(seed_value * 1000 + 7);
	Vector<PlanEntry> plan = _make_plan(pool, start_p, end_p, path, rng.ptr());
	if (plan.empty()) {
		WARN_PRINT("LineScatter2D: nothing to place. The line is shorter than the smallest piece, or count = 0 in EvenCount.");
		return;
	}

	real_t csize = MAX(chunk_size, 1.0);
	Vector<Bucket> buckets;
	Map<String, int> bucket_index;
	for (int i = 0; i < plan.size(); i++) {
		LineScatterPiece2D *piece = plan[i].piece;
		Transform2D xf = _place(piece, plan[i].s, path, rng.ptr());
		Vector2 o = xf.elements[2];
		String ck = String::num_int64((int64_t)piece->get_instance_id()) + "_" +
				String::num_int64(int(Math::floor(o.x / csize))) + "_" +
				String::num_int64(int(Math::floor(o.y / csize)));
		if (!bucket_index.has(ck)) {
			Bucket bk;
			bk.piece = piece;
			buckets.push_back(bk);
			bucket_index[ck] = buckets.size() - 1;
		}
		buckets.write[bucket_index[ck]].xforms.push_back(xf);
	}

	real_t reach = 0.0;
	for (int i = 0; i < plan.size(); i++) {
		real_t edge = plan[i].s;
		if (fit_mode == FIT_BY_LENGTH) edge += plan[i].piece->piece_length() * 0.5;
		reach = MAX(reach, edge);
	}
	print_line(String("LineScatter2D: placed ") + String::num_int64(plan.size()) + " pieces on a line " + String::num(total, 1) + " px long");
	if (reach > total + 0.01) {
		print_line(String("LineScatter2D: the line was extended to ") + String::num(reach, 1) +
				" px so that all pieces fit (extend_line_to_fit_count).");
	}
	_spawn(buckets);
}

void LineScatter2D::clear_generated() {
	Node *old = get_node_or_null(NodePath(LS2D_GENERATED));
	if (old) {
		remove_child(old);
		memdelete(old);
	}
}

// =====================================================================
// create the nodes
void LineScatter2D::_spawn(const Vector<Bucket> &buckets) {
	Node2D *container = nullptr;
	if (y_sort_children) {
		container = memnew(YSort());
	} else {
		container = memnew(Node2D());
	}
	container->set_name(LS2D_GENERATED);
	add_child(container);

	Node *root = nullptr;
	bool bake = bake_into_scene && Engine::get_singleton()->is_editor_hint();
	if (bake) {
		root = get_tree()->get_edited_scene_root();
		bake = (root != nullptr);
	}
	if (bake) container->set_owner(root);

	for (int n = 0; n < buckets.size(); n++) {
		LineScatterPiece2D *piece = buckets[n].piece;
		const Vector<Transform2D> &xforms = buckets[n].xforms;
		if (!piece) continue;

		// with y-sort every instance must be a direct child of the YSort container
		Node2D *chunk = container;
		if (!y_sort_children) {
			chunk = memnew(Node2D());
			chunk->set_name(String(piece->get_name()) + "_" + String::num_int64(n));
			container->add_child(chunk);
			if (bake) chunk->set_owner(root);
		}

		Transform2D base = piece->base_transform();
		Transform2D shift(0.0, piece->shift_vector());
		bool is_texture = piece->get_scene().is_null() && piece->get_texture().is_valid();

		// simple collision for textures only (when add_collision is on)
		Ref<Shape2D> col_shape;
		Transform2D col_off;
		if (is_texture && piece->is_add_collision() && piece->has_collision()) {
			col_shape = piece->make_collision_shape();
			col_off = piece->collision_offset();
		}

		// MultiMesh: one per chunk (not used together with y-sort)
		if (!y_sort_children && is_texture && piece->is_use_multimesh()) {
			Ref<MultiMesh> mm = memnew(MultiMesh());
			mm->set_transform_format(MultiMesh::TRANSFORM_2D);
			mm->set_instance_count(xforms.size());
			Ref<QuadMesh> quad = memnew(QuadMesh());
			quad->set_size(piece->get_texture_size());
			mm->set_mesh(quad);
			// QuadMesh is Y-up, canvas is Y-down: flip it back
			Transform2D flip_y(1, 0, 0, -1, 0, 0);
			for (int i = 0; i < xforms.size(); i++) {
				mm->set_instance_transform_2d(i, xforms[i] * shift * base * flip_y);
			}
			MultiMeshInstance2D *mmi = memnew(MultiMeshInstance2D());
			mmi->set_name("mm");
			mmi->set_multimesh(mm);
			mmi->set_texture(piece->get_texture());
			chunk->add_child(mmi);
			piece->apply_settings(mmi);
			mmi->set_z_index(piece->get_z_index());
			if (bake) mmi->set_owner(root);
			if (col_shape.is_valid()) {
				for (int i = 0; i < xforms.size(); i++) {
					StaticBody2D *body2 = memnew(StaticBody2D());
					body2->set_transform(xforms[i] * shift);
					CollisionShape2D *cs2 = memnew(CollisionShape2D());
					cs2->set_shape(col_shape);
					cs2->set_transform(col_off);
					body2->add_child(cs2);
					chunk->add_child(body2);
					if (bake) {
						body2->set_owner(root);
						cs2->set_owner(root);
					}
				}
			}
			continue;
		}

		for (int i = 0; i < xforms.size(); i++) {
			Transform2D place = xforms[i] * shift;
			Node2D *inst = nullptr;
			Vector<Node *> extra_nodes; // nodes created by code (not from a .tscn) that need an owner
			bool body_mode = false;
			if (piece->get_scene().is_valid()) {
				Node *inst_node = piece->get_scene()->instance();
				inst = Object::cast_to<Node2D>(inst_node);
				if (!inst) {
					if (inst_node) memdelete(inst_node);
					continue;
				}
			} else if (piece->get_texture().is_valid()) {
				Sprite *sp = memnew(Sprite());
				sp->set_texture(piece->get_texture());
				if (col_shape.is_valid()) {
					// StaticBody2D (at the piece's place) -> Sprite (with the fix) + collision shape
					StaticBody2D *body = memnew(StaticBody2D());
					sp->set_transform(base);
					CollisionShape2D *cs = memnew(CollisionShape2D());
					cs->set_shape(col_shape);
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
			if (body_mode) {
				inst->set_transform(place);
			} else {
				inst->set_transform(place * base);
			}
			piece->apply_settings(inst);
			inst->set_z_index(piece->get_z_index());
			// the owner is set on the piece's root only: a .tscn is saved as an instance, not unpacked
			if (bake) {
				inst->set_owner(root);
				for (int e = 0; e < extra_nodes.size(); e++) extra_nodes[e]->set_owner(root);
			}
		}
	}
}

// =====================================================================
LineScatter2D::LineScatter2D() {
	shape = SHAPE_LINE;
	line_vector = Vector2(400, 0);
	square_size = Vector2(400, 400);
	circle_radius = 200.0;

	fit_mode = FIT_BY_LENGTH;
	count = 0;
	spacing = 0.0;
	stretch_to_fit = false;
	extend_line_to_fit_count = true;
	side_jitter = 0.0;
	seed_value = 1;

	y_sort_children = false;
	chunk_size = 512.0;
	bake_into_scene = true;
	generate_at_runtime = false;
	hide_preview = false;

	_build_pending = false;

	_sig_shape = SHAPE_LINE;
	_sig_radius = 0.0;
	_sig_valid = false;
}
