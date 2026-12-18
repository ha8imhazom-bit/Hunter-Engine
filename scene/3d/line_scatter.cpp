#include "line_scatter.h"
#include "core/engine.h"
#include "core/math/math_funcs.h"
#include "scene/3d/collision_object.h"
#include "scene/3d/collision_shape.h"
#include "scene/3d/mesh_instance.h"
#include "scene/3d/multimesh_instance.h"
#include "scene/3d/physics_body.h"
#include "scene/3d/position_3d.h"
#include "scene/main/scene_tree.h"
#include "scene/resources/material.h"
#include "scene/resources/multimesh.h"
#include "scene/resources/world.h"
#include "servers/physics_server.h"

static const char *LS_GENERATED = "_generated";

// =====================================================================
void LineScatter::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_shape", "v"), &LineScatter::set_shape);
	ClassDB::bind_method(D_METHOD("get_shape"), &LineScatter::get_shape);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "shape", PROPERTY_HINT_ENUM, "Line,Square,Circle"), "set_shape", "get_shape");

	ClassDB::bind_method(D_METHOD("set_line_vector", "v"), &LineScatter::set_line_vector);
	ClassDB::bind_method(D_METHOD("get_line_vector"), &LineScatter::get_line_vector);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR3, "line_vector"), "set_line_vector", "get_line_vector");

	ClassDB::bind_method(D_METHOD("set_square_size", "v"), &LineScatter::set_square_size);
	ClassDB::bind_method(D_METHOD("get_square_size"), &LineScatter::get_square_size);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "square_size"), "set_square_size", "get_square_size");

	ClassDB::bind_method(D_METHOD("set_circle_radius", "v"), &LineScatter::set_circle_radius);
	ClassDB::bind_method(D_METHOD("get_circle_radius"), &LineScatter::get_circle_radius);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "circle_radius"), "set_circle_radius", "get_circle_radius");

	ClassDB::bind_method(D_METHOD("set_fit_mode", "v"), &LineScatter::set_fit_mode);
	ClassDB::bind_method(D_METHOD("get_fit_mode"), &LineScatter::get_fit_mode);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "fit_mode", PROPERTY_HINT_ENUM, "ByLength,FixedSpacing,EvenCount"), "set_fit_mode", "get_fit_mode");

	ClassDB::bind_method(D_METHOD("set_count", "v"), &LineScatter::set_count);
	ClassDB::bind_method(D_METHOD("get_count"), &LineScatter::get_count);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "count"), "set_count", "get_count");

	ClassDB::bind_method(D_METHOD("set_spacing", "v"), &LineScatter::set_spacing);
	ClassDB::bind_method(D_METHOD("get_spacing"), &LineScatter::get_spacing);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "spacing"), "set_spacing", "get_spacing");

	ClassDB::bind_method(D_METHOD("set_stretch_to_fit", "v"), &LineScatter::set_stretch_to_fit);
	ClassDB::bind_method(D_METHOD("is_stretch_to_fit"), &LineScatter::is_stretch_to_fit);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "stretch_to_fit"), "set_stretch_to_fit", "is_stretch_to_fit");

	ClassDB::bind_method(D_METHOD("set_extend_line_to_fit_count", "v"), &LineScatter::set_extend_line_to_fit_count);
	ClassDB::bind_method(D_METHOD("is_extend_line_to_fit_count"), &LineScatter::is_extend_line_to_fit_count);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "extend_line_to_fit_count"), "set_extend_line_to_fit_count", "is_extend_line_to_fit_count");

	ClassDB::bind_method(D_METHOD("set_side_jitter", "v"), &LineScatter::set_side_jitter);
	ClassDB::bind_method(D_METHOD("get_side_jitter"), &LineScatter::get_side_jitter);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "side_jitter"), "set_side_jitter", "get_side_jitter");

	ClassDB::bind_method(D_METHOD("set_seed_value", "v"), &LineScatter::set_seed_value);
	ClassDB::bind_method(D_METHOD("get_seed_value"), &LineScatter::get_seed_value);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "seed_value"), "set_seed_value", "get_seed_value");

	ClassDB::bind_method(D_METHOD("set_ground_mask", "v"), &LineScatter::set_ground_mask);
	ClassDB::bind_method(D_METHOD("get_ground_mask"), &LineScatter::get_ground_mask);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "ground_mask", PROPERTY_HINT_LAYERS_3D_PHYSICS), "set_ground_mask", "get_ground_mask");

	ClassDB::bind_method(D_METHOD("set_use_raycast", "v"), &LineScatter::set_use_raycast);
	ClassDB::bind_method(D_METHOD("is_use_raycast"), &LineScatter::is_use_raycast);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "use_raycast"), "set_use_raycast", "is_use_raycast");

	ClassDB::bind_method(D_METHOD("set_ray_up", "v"), &LineScatter::set_ray_up);
	ClassDB::bind_method(D_METHOD("get_ray_up"), &LineScatter::get_ray_up);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "ray_up"), "set_ray_up", "get_ray_up");

	ClassDB::bind_method(D_METHOD("set_ray_down", "v"), &LineScatter::set_ray_down);
	ClassDB::bind_method(D_METHOD("get_ray_down"), &LineScatter::get_ray_down);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "ray_down"), "set_ray_down", "get_ray_down");

	ClassDB::bind_method(D_METHOD("set_floor_name", "v"), &LineScatter::set_floor_name);
	ClassDB::bind_method(D_METHOD("get_floor_name"), &LineScatter::get_floor_name);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "floor_name"), "set_floor_name", "get_floor_name");

	ClassDB::bind_method(D_METHOD("set_require_floor", "v"), &LineScatter::set_require_floor);
	ClassDB::bind_method(D_METHOD("is_require_floor"), &LineScatter::is_require_floor);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "require_floor"), "set_require_floor", "is_require_floor");

	ClassDB::bind_method(D_METHOD("set_cast_from_below", "v"), &LineScatter::set_cast_from_below);
	ClassDB::bind_method(D_METHOD("is_cast_from_below"), &LineScatter::is_cast_from_below);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "cast_from_below"), "set_cast_from_below", "is_cast_from_below");

	ClassDB::bind_method(D_METHOD("set_chunk_size", "v"), &LineScatter::set_chunk_size);
	ClassDB::bind_method(D_METHOD("get_chunk_size"), &LineScatter::get_chunk_size);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "chunk_size"), "set_chunk_size", "get_chunk_size");

	ClassDB::bind_method(D_METHOD("set_bake_into_scene", "v"), &LineScatter::set_bake_into_scene);
	ClassDB::bind_method(D_METHOD("is_bake_into_scene"), &LineScatter::is_bake_into_scene);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "bake_into_scene"), "set_bake_into_scene", "is_bake_into_scene");

	ClassDB::bind_method(D_METHOD("set_generate_at_runtime", "v"), &LineScatter::set_generate_at_runtime);
	ClassDB::bind_method(D_METHOD("is_generate_at_runtime"), &LineScatter::is_generate_at_runtime);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "generate_at_runtime"), "set_generate_at_runtime", "is_generate_at_runtime");

	ClassDB::bind_method(D_METHOD("set_generate_toggle", "v"), &LineScatter::_set_generate_toggle);
	ClassDB::bind_method(D_METHOD("get_generate_toggle"), &LineScatter::_get_generate_toggle);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "generate"), "set_generate_toggle", "get_generate_toggle");

	ClassDB::bind_method(D_METHOD("set_clear_toggle", "v"), &LineScatter::_set_clear_toggle);
	ClassDB::bind_method(D_METHOD("get_clear_toggle"), &LineScatter::_get_clear_toggle);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "clear"), "set_clear_toggle", "get_clear_toggle");

	ClassDB::bind_method(D_METHOD("set_hide_preview_ui", "v"), &LineScatter::_set_hide_preview_ui);
	ClassDB::bind_method(D_METHOD("get_hide_preview_ui"), &LineScatter::_get_hide_preview_ui);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "hide_preview"), "set_hide_preview_ui", "get_hide_preview_ui");

	ClassDB::bind_method(D_METHOD("build"), &LineScatter::build);
	ClassDB::bind_method(D_METHOD("clear_generated"), &LineScatter::clear_generated);
}

// =====================================================================
void LineScatter::_set_generate_toggle(bool v) {
	if (v && Engine::get_singleton()->is_editor_hint() && is_inside_tree()) build();
}
void LineScatter::_set_clear_toggle(bool v) {
	if (v && Engine::get_singleton()->is_editor_hint() && is_inside_tree()) clear_generated();
}
void LineScatter::_set_hide_preview_ui(bool v) {
	hide_preview = v;
	if (_debug) _debug->set_visible(!v);
}

void LineScatter::_notification(int p_what) {
	if (p_what == NOTIFICATION_READY) {
		if (Engine::get_singleton()->is_editor_hint()) {
			if (_debug == nullptr) {
				_debug = memnew(ImmediateGeometry());
				Ref<SpatialMaterial> m = memnew(SpatialMaterial());
				m->set_flag(SpatialMaterial::FLAG_UNSHADED, true);
				m->set_albedo(Color(1.0, 0.6, 0.1));
				_debug->set_material_override(m);
				add_child(_debug);
				_debug->set_visible(!hide_preview);
			}
			set_process(true);
			_redraw_preview();
		} else if (generate_at_runtime || get_node_or_null(NodePath(LS_GENERATED)) == nullptr) {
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
	}
}

String LineScatter::get_configuration_warning() const {
	for (int i = 0; i < get_child_count(); i++) {
		if (Object::cast_to<LineScatterPiece>(get_child(i))) return "";
	}
	return "Add LineScatterPiece as a child (one or more).";
}

// =====================================================================
// pieces
void LineScatter::_gather_pieces(Vector<LineScatterPiece *> &pool, LineScatterPiece *&start_p, LineScatterPiece *&end_p) {
	for (int i = 0; i < get_child_count(); i++) {
		LineScatterPiece *p = Object::cast_to<LineScatterPiece>(get_child(i));
		if (!p) continue;
		if (!p->is_enabled()) continue;
		if (!p->prepare()) continue;
		if (p->get_is_start_piece() || p->get_is_end_piece()) {
			if (p->get_is_start_piece()) {
				if (start_p == nullptr) {
					start_p = p;
				} else {
					WARN_PRINT(String("LineScatter: more than one Start piece, '") + String(p->get_name()) + "' ignored as Start.");
				}
			}
			if (p->get_is_end_piece()) {
				if (end_p == nullptr) {
					end_p = p;
				} else {
					WARN_PRINT(String("LineScatter: more than one End piece, '") + String(p->get_name()) + "' ignored as End.");
				}
			}
		} else {
			pool.push_back(p);
		}
	}
}

LineScatterPiece *LineScatter::_pick(const Vector<LineScatterPiece *> &list, RandomNumberGenerator *rng) const {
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
Vector<Vector3> LineScatter::_marker_points() const {
	Vector<Vector3> pts;
	for (int i = 0; i < get_child_count(); i++) {
		Position3D *m = Object::cast_to<Position3D>(get_child(i));
		if (m) pts.push_back(m->get_transform().origin);
	}
	return pts;
}

LineScatter::PathData LineScatter::_make_path() const {
	PathData path;
	if (shape == SHAPE_SQUARE) {
		real_t hx = square_size.x * 0.5;
		real_t hz = square_size.y * 0.5;
		path.pts.push_back(Vector3(-hx, 0, -hz));
		path.pts.push_back(Vector3(hx, 0, -hz));
		path.pts.push_back(Vector3(hx, 0, hz));
		path.pts.push_back(Vector3(-hx, 0, hz));
		path.pts.push_back(Vector3(-hx, 0, -hz));
		path.closed = true;
	} else if (shape == SHAPE_CIRCLE) {
		int segs = int(CLAMP(Math::ceil(Math_TAU * circle_radius / 0.5), 24, 512));
		for (int i = 0; i <= segs; i++) {
			real_t a = Math_TAU * real_t(i) / real_t(segs);
			path.pts.push_back(Vector3(Math::cos(a), 0, Math::sin(a)) * circle_radius);
		}
		path.closed = true;
	} else {
		path.pts = _marker_points();
		if (path.pts.size() < 2) {
			path.pts.clear();
			path.pts.push_back(Vector3());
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

LineScatter::Sample LineScatter::_sample(const PathData &path, real_t s) const {
	Sample out;
	const Vector<Vector3> &pts = path.pts;
	real_t total = path.len;
	if (s > total && !path.closed && pts.size() >= 2) {
		// past the end of the line: keep going in the direction of the last segment
		Vector3 last = pts[pts.size() - 1];
		Vector3 prev = pts[pts.size() - 2];
		Vector3 ld = (last - prev).normalized();
		out.pos = last + ld * (s - total);
		out.dir = ld;
		return out;
	}
	s = CLAMP(s, 0.0, total);
	int i = 1;
	while (i < pts.size() - 1 && path.cum[i] < s) i++;
	Vector3 a = pts[i - 1];
	Vector3 b = pts[i];
	real_t seg = path.cum[i] - path.cum[i - 1];
	real_t t = 0.0;
	if (seg > 0.0) t = (s - path.cum[i - 1]) / seg;
	out.pos = a.linear_interpolate(b, t);
	out.dir = (b - a).normalized();
	return out;
}

void LineScatter::_redraw_preview() {
	if (_debug == nullptr) return;
	PathData path = _make_path();
	_debug->clear();
	_debug->begin(Mesh::PRIMITIVE_LINE_STRIP);
	for (int i = 0; i < path.pts.size(); i++) {
		_debug->add_vertex(path.pts[i] + Vector3(0, 0.2, 0));
	}
	_debug->end();
}

void LineScatter::_check_preview_changed() {
	Vector<Vector3> cur = _marker_points();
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
	_redraw_preview();
}

// =====================================================================
// plan: which piece and where (s = centre of the piece along the line)
Vector<LineScatter::PlanEntry> LineScatter::_make_plan(const Vector<LineScatterPiece *> &pool, LineScatterPiece *start_p,
		LineScatterPiece *end_p, const PathData &path, RandomNumberGenerator *rng) const {
	real_t total = path.len;
	bool closed = path.closed;

	// unbounded = the line grows so that all `count` pieces fit (open lines only)
	bool unbounded = count > 0 && extend_line_to_fit_count && !closed;

	if (fit_mode == FIT_BY_LENGTH) {
		return _plan_by_length(pool, start_p, end_p, total, unbounded, rng);
	}

	Vector<real_t> positions;
	if (fit_mode == FIT_FIXED_SPACING) {
		real_t step = MAX(spacing, 0.01);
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
		LineScatterPiece *p = nullptr;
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

Vector<LineScatter::PlanEntry> LineScatter::_plan_by_length(const Vector<LineScatterPiece *> &pool, LineScatterPiece *start_p,
		LineScatterPiece *end_p, real_t total, bool unbounded, RandomNumberGenerator *rng) const {
	struct Seq {
		LineScatterPiece *p;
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
		Vector<LineScatterPiece *> fit;
		for (int i = 0; i < pool.size(); i++) {
			if (cursor + pool[i]->piece_length() <= avail + 0.0001) fit.push_back(pool[i]);
		}
		if (fit.empty()) break;
		LineScatterPiece *chosen = _pick(fit, rng);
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
// raycast
bool LineScatter::_matches(Object *collider) const {
	if (!require_floor) return true;
	String k = floor_name.to_lower();
	Node *n = Object::cast_to<Node>(collider);
	for (int depth = 0; depth < 2; depth++) {
		if (!n) break;
		if (String(n->get_name()).to_lower().find(k) != -1) return true;
		n = n->get_parent();
	}
	return false;
}

// keeps casting through any collider that doesn't match the name (wall, roof...) until it finds the ground
bool LineScatter::_walk_ray(PhysicsDirectSpaceState *space, const Vector3 &from, const Vector3 &to, Vector3 &r_pos, Vector3 &r_normal) {
	Set<RID> skip;
	for (int i = 0; i < 8; i++) {
		PhysicsDirectSpaceState::RayResult res;
		bool has = space->intersect_ray(from, to, res, skip, ground_mask);
		if (!has) return false;
		Object *col = res.collider;
		if (_matches(col)) {
			r_pos = res.position;
			r_normal = res.normal;
			return true;
		}
		CollisionObject *co = Object::cast_to<CollisionObject>(col);
		if (co) {
			skip.insert(co->get_rid());
		} else {
			return false;
		}
	}
	return false;
}

bool LineScatter::_find_surface(PhysicsDirectSpaceState *space, const Vector3 &wpos, Vector3 &r_pos, Vector3 &r_normal) {
	Vector3 top = wpos + Vector3(0, 1, 0) * ray_up;
	Vector3 bottom = wpos - Vector3(0, 1, 0) * ray_down;
	if (_walk_ray(space, top, bottom, r_pos, r_normal)) return true;
	if (cast_from_below) return _walk_ray(space, bottom, top, r_pos, r_normal);
	return false;
}

// =====================================================================
// transform of one piece (relative to this node)
LineScatter::Placed LineScatter::_place(LineScatterPiece *piece, real_t s, const PathData &path, PhysicsDirectSpaceState *space,
		RandomNumberGenerator *rng) {
	Sample smp = _sample(path, s);
	Vector3 gpos = get_global_transform().xform(smp.pos);
	Vector3 gdir = get_global_transform().basis.xform(smp.dir);
	gdir.y = 0.0;
	if (gdir.length() < 0.0001) gdir = Vector3(1, 0, 0);
	gdir = gdir.normalized();

	if (side_jitter > 0.0) {
		Vector3 side = Vector3(0, 1, 0).cross(gdir).normalized();
		gpos += side * rng->randf_range(-side_jitter, side_jitter);
	}

	Vector3 normal(0, 1, 0);
	Placed out;
	out.ground = true;
	if (use_raycast && space) {
		Vector3 hp, hn;
		if (_find_surface(space, gpos, hp, hn)) {
			gpos = hp;
			normal = hn;
		} else {
			out.ground = false;
		}
	}
	gpos.y += piece->get_y_offset();

	Vector3 up = Vector3(0, 1, 0).linear_interpolate(normal, piece->get_align_to_normal()).normalized();
	Vector3 fwd = (gdir - up * gdir.dot(up)).normalized();
	Basis b;
	if (piece->get_forward_axis() == LineScatterPiece::FORWARD_X) {
		b.set_axis(0, fwd);
		b.set_axis(1, up);
		b.set_axis(2, fwd.cross(up));
	} else {
		b.set_axis(0, up.cross(fwd));
		b.set_axis(1, up);
		b.set_axis(2, fwd);
	}
	Transform world_xf(b, gpos);
	out.xf = get_global_transform().affine_inverse() * world_xf;
	return out;
}

// =====================================================================
// build / clear
void LineScatter::build() {
	clear_generated();

	Vector<LineScatterPiece *> pool;
	LineScatterPiece *start_p = nullptr;
	LineScatterPiece *end_p = nullptr;
	_gather_pieces(pool, start_p, end_p);
	if (pool.empty() && start_p == nullptr && end_p == nullptr) {
		WARN_PRINT("LineScatter: no valid LineScatterPiece (set a scene or a mesh on each one).");
		return;
	}

	// print each piece's size and the length used (so you can compare it with the real size)
	Vector<LineScatterPiece *> shown = pool;
	if (start_p != nullptr) shown.push_back(start_p);
	if (end_p != nullptr && end_p != start_p) shown.push_back(end_p);
	for (int i = 0; i < shown.size(); i++) {
		LineScatterPiece *pc = shown[i];
		String axis_name = (pc->get_forward_axis() == LineScatterPiece::FORWARD_Z) ? "Z" : "X";
		print_line(String("LineScatter: piece '") + String(pc->get_name()) + "' | axis on line = " + axis_name +
				" | length used = " + String::num(pc->piece_length(), 2) + " m");
	}

	PathData path = _make_path();
	real_t total = path.len;
	if (total < 0.01) {
		WARN_PRINT("LineScatter: line length is zero.");
		return;
	}

	Ref<RandomNumberGenerator> rng = memnew(RandomNumberGenerator);
	rng->set_seed(seed_value * 1000 + 7);
	Vector<PlanEntry> plan = _make_plan(pool, start_p, end_p, path, rng.ptr());
	if (plan.empty()) {
		WARN_PRINT("LineScatter: nothing to place. The line is shorter than the smallest piece, or count = 0 in EvenCount.");
		return;
	}

	PhysicsDirectSpaceState *space = nullptr;
	if (use_raycast) {
		Ref<World> w = get_world();
		if (w.is_valid()) space = w->get_direct_space_state();
	}

	real_t csize = MAX(chunk_size, 0.1);
	Vector<Bucket> buckets;
	Map<String, int> bucket_index;
	int missing = 0;
	for (int i = 0; i < plan.size(); i++) {
		LineScatterPiece *piece = plan[i].piece;
		Placed res = _place(piece, plan[i].s, path, space, rng.ptr());
		if (!res.ground) missing++;
		const Transform &xf = res.xf;
		String ck = String::num_int64((int64_t)piece->get_instance_id()) + "_" +
				String::num_int64(int(Math::floor(xf.origin.x / csize))) + "_" +
				String::num_int64(int(Math::floor(xf.origin.z / csize)));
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
	print_line(String("LineScatter: placed ") + String::num_int64(plan.size()) + " pieces on a line " + String::num(total, 1) + " m long");
	if (reach > total + 0.01) {
		print_line(String("LineScatter: the line was extended to ") + String::num(reach, 1) +
				" m so that all pieces fit (extend_line_to_fit_count).");
	}
	if (missing > 0) {
		print_line(String::num_int64(missing) + " pieces found no ground below them (kept at the line height). Check floor_name / ground_mask / ray_up / ray_down.");
	}
	_spawn(buckets);
}

void LineScatter::clear_generated() {
	Node *old = get_node_or_null(NodePath(LS_GENERATED));
	if (old) {
		remove_child(old);
		memdelete(old);
	}
}

// =====================================================================
// create the nodes
void LineScatter::_spawn(const Vector<Bucket> &buckets) {
	Spatial *container = memnew(Spatial());
	container->set_name(LS_GENERATED);
	add_child(container);

	Node *root = nullptr;
	bool bake = bake_into_scene && Engine::get_singleton()->is_editor_hint();
	if (bake) {
		root = get_tree()->get_edited_scene_root();
		bake = (root != nullptr);
	}
	if (bake) container->set_owner(root);

	for (int n = 0; n < buckets.size(); n++) {
		LineScatterPiece *piece = buckets[n].piece;
		const Vector<Transform> &xforms = buckets[n].xforms;
		if (!piece) continue;

		Spatial *chunk = memnew(Spatial());
		chunk->set_name(String(piece->get_name()) + "_" + String::num_int64(n));
		container->add_child(chunk);
		if (bake) chunk->set_owner(root);

		Transform base = piece->base_transform();
		Transform shift(Basis(), piece->shift_vector());
		bool is_mesh = piece->get_scene().is_null() && piece->get_mesh().is_valid();

		// simple collision for meshes only (when add_collision is on)
		Ref<Shape> col_shape;
		Transform col_off;
		if (is_mesh && piece->is_add_collision() && piece->has_collision()) {
			LineScatterPiece::CollisionSlice cd = piece->get_collision_slice();
			col_shape = piece->make_collision_shape(cd);
			col_off = Transform(Basis(), cd.center);
		}

		// MultiMesh: one per chunk
		if (is_mesh && piece->is_use_multimesh()) {
			Ref<MultiMesh> mm = memnew(MultiMesh());
			mm->set_transform_format(MultiMesh::TRANSFORM_3D);
			mm->set_instance_count(xforms.size());
			mm->set_mesh(piece->get_mesh());
			for (int i = 0; i < xforms.size(); i++) {
				mm->set_instance_transform(i, xforms[i] * shift * base);
			}
			MultiMeshInstance *mmi = memnew(MultiMeshInstance());
			mmi->set_name("mm");
			mmi->set_multimesh(mm);
			chunk->add_child(mmi);
			piece->apply_settings(mmi);
			if (bake) mmi->set_owner(root);
			if (col_shape.is_valid()) {
				for (int i = 0; i < xforms.size(); i++) {
					StaticBody *body2 = memnew(StaticBody());
					body2->set_transform(xforms[i] * shift);
					CollisionShape *cs2 = memnew(CollisionShape());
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
			Transform place = xforms[i] * shift;
			Spatial *inst = nullptr;
			Vector<Node *> extra_nodes; // nodes created by code (not from a .tscn) that need an owner
			bool body_mode = false;
			if (piece->get_scene().is_valid()) {
				Node *inst_node = piece->get_scene()->instance();
				inst = Object::cast_to<Spatial>(inst_node);
				if (!inst) {
					if (inst_node) memdelete(inst_node);
					continue;
				}
			} else if (piece->get_mesh().is_valid()) {
				MeshInstance *mi = memnew(MeshInstance());
				mi->set_mesh(piece->get_mesh());
				if (col_shape.is_valid()) {
					// StaticBody (at the piece's place) -> Mesh (with the fix) + collision shape
					StaticBody *body = memnew(StaticBody());
					mi->set_transform(base);
					CollisionShape *cs = memnew(CollisionShape());
					cs->set_shape(col_shape);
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
			if (body_mode) {
				inst->set_transform(place);
			} else {
				inst->set_transform(place * base);
			}
			piece->apply_settings(inst);
			// the owner is set on the piece's root only: a .tscn is saved as an instance, not unpacked
			if (bake) {
				inst->set_owner(root);
				for (int e = 0; e < extra_nodes.size(); e++) extra_nodes[e]->set_owner(root);
			}
		}
	}
}

// =====================================================================
LineScatter::LineScatter() {
	shape = SHAPE_LINE;
	line_vector = Vector3(20, 0, 0);
	square_size = Vector2(20, 20);
	circle_radius = 10.0;

	fit_mode = FIT_BY_LENGTH;
	count = 0;
	spacing = 0.0;
	stretch_to_fit = false;
	extend_line_to_fit_count = true;
	side_jitter = 0.0;
	seed_value = 1;

	ground_mask = 1;
	use_raycast = true;
	ray_up = 100.0;
	ray_down = 200.0;
	floor_name = "floor";
	require_floor = true;
	cast_from_below = true;

	chunk_size = 32.0;
	bake_into_scene = true;
	generate_at_runtime = false;
	hide_preview = false;

	_debug = nullptr;
	_build_pending = false;

	_sig_shape = SHAPE_LINE;
	_sig_radius = 0.0;
	_sig_valid = false;
}
