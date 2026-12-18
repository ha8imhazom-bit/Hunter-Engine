#ifndef LINE_SCATTER_PIECE_H
#define LINE_SCATTER_PIECE_H

#include "scene/3d/spatial.h"
#include "scene/resources/box_shape.h"
#include "scene/resources/cylinder_shape.h"
#include "scene/resources/material.h"
#include "scene/resources/mesh.h"
#include "scene/resources/packed_scene.h"
#include "scene/resources/shape.h"

class LineScatterPiece : public Spatial {
	GDCLASS(LineScatterPiece, Spatial);

public:
	enum ForwardAxis { FORWARD_X,
		FORWARD_Z };
	enum CollisionShapeType { COLLISION_AUTO,
		COLLISION_CYLINDER,
		COLLISION_BOX };

	struct CollisionSlice {
		Vector3 center;
		Vector2 half;
		real_t radius = 0.05;
		real_t height = 0.05;
		bool is_box = true;
	};

private:
	bool enabled;

	Ref<PackedScene> scene;
	Ref<Mesh> mesh;
	Ref<Material> material_override;
	bool cast_shadows;
	real_t draw_distance;

	bool is_start_piece;
	bool is_end_piece;
	real_t weight;

	ForwardAxis forward_axis;
	real_t length;
	real_t gap;
	bool include_collision_in_length;

	Vector3 rotation_fix_degrees;
	Vector3 scale_fix;
	bool flip;
	real_t y_offset;
	bool snap_bottom;
	real_t align_to_normal;

	bool use_multimesh;
	bool add_collision;
	CollisionShapeType collision_shape;
	real_t collision_height;
	real_t collision_size_scale;

	// computed in prepare()
	AABB aabb;
	bool has_col;
	CollisionSlice col;
	real_t ext_min;
	real_t ext_max;

	void _compute_extent();
	Vector2 _col_range(const CollisionSlice &c) const;
	bool _col_is_box(const CollisionSlice &c) const;
	CollisionSlice _base_slice(const Ref<Mesh> &m, const Transform &base) const;

protected:
	static void _bind_methods();
	String get_configuration_warning() const;

public:
	bool prepare();
	Transform base_transform() const;
	real_t piece_length() const; // computed length on the line
	Vector3 shift_vector() const;
	void apply_settings(Node *node) const;
	Ref<Shape> make_collision_shape(const CollisionSlice &c) const;

	bool has_collision() const { return has_col; }
	CollisionSlice get_collision_slice() const { return col; }

	// getters / setters
	void set_enabled(bool v) { enabled = v; }
	bool is_enabled() const { return enabled; }
	void set_scene(const Ref<PackedScene> &v) {
		scene = v;
#ifdef TOOLS_ENABLED
		if (is_inside_tree()) update_configuration_warning();
#endif
	}
	Ref<PackedScene> get_scene() const { return scene; }
	void set_mesh(const Ref<Mesh> &v) {
		mesh = v;
#ifdef TOOLS_ENABLED
		if (is_inside_tree()) update_configuration_warning();
#endif
	}
	Ref<Mesh> get_mesh() const { return mesh; }
	void set_material_override(const Ref<Material> &v) { material_override = v; }
	Ref<Material> get_material_override() const { return material_override; }
	void set_cast_shadows(bool v) { cast_shadows = v; }
	bool is_cast_shadows() const { return cast_shadows; }
	void set_draw_distance(real_t v) { draw_distance = v; }
	real_t get_draw_distance() const { return draw_distance; }

	void set_is_start_piece(bool v) { is_start_piece = v; }
	bool get_is_start_piece() const { return is_start_piece; }
	void set_is_end_piece(bool v) { is_end_piece = v; }
	bool get_is_end_piece() const { return is_end_piece; }
	void set_weight(real_t v) { weight = v; }
	real_t get_weight() const { return weight; }

	void set_forward_axis(ForwardAxis v) { forward_axis = v; }
	ForwardAxis get_forward_axis() const { return forward_axis; }
	void set_length(real_t v) { length = v; }
	real_t get_length() const { return length; }
	void set_gap(real_t v) { gap = v; }
	real_t get_gap() const { return gap; }
	void set_include_collision_in_length(bool v) { include_collision_in_length = v; }
	bool is_include_collision_in_length() const { return include_collision_in_length; }

	void set_rotation_fix_degrees(const Vector3 &v) { rotation_fix_degrees = v; }
	Vector3 get_rotation_fix_degrees() const { return rotation_fix_degrees; }
	void set_scale_fix(const Vector3 &v) { scale_fix = v; }
	Vector3 get_scale_fix() const { return scale_fix; }
	void set_flip(bool v) { flip = v; }
	bool is_flip() const { return flip; }
	void set_y_offset(real_t v) { y_offset = v; }
	real_t get_y_offset() const { return y_offset; }
	void set_snap_bottom(bool v) { snap_bottom = v; }
	bool is_snap_bottom() const { return snap_bottom; }
	void set_align_to_normal(real_t v) { align_to_normal = v; }
	real_t get_align_to_normal() const { return align_to_normal; }

	void set_use_multimesh(bool v) { use_multimesh = v; }
	bool is_use_multimesh() const { return use_multimesh; }
	void set_add_collision(bool v) { add_collision = v; }
	bool is_add_collision() const { return add_collision; }
	void set_collision_shape(CollisionShapeType v) { collision_shape = v; }
	CollisionShapeType get_collision_shape() const { return collision_shape; }
	void set_collision_height(real_t v) { collision_height = v; }
	real_t get_collision_height() const { return collision_height; }
	void set_collision_size_scale(real_t v) { collision_size_scale = v; }
	real_t get_collision_size_scale() const { return collision_size_scale; }

	LineScatterPiece();
};

VARIANT_ENUM_CAST(LineScatterPiece::ForwardAxis);
VARIANT_ENUM_CAST(LineScatterPiece::CollisionShapeType);
#endif
