#ifndef LINE_SCATTER_PIECE_2D_H
#define LINE_SCATTER_PIECE_2D_H

#include "scene/2d/node_2d.h"
#include "scene/resources/circle_shape_2d.h"
#include "scene/resources/material.h"
#include "scene/resources/packed_scene.h"
#include "scene/resources/rectangle_shape_2d.h"
#include "scene/resources/shape_2d.h"
#include "scene/resources/texture.h"

class LineScatterPiece2D : public Node2D {
	GDCLASS(LineScatterPiece2D, Node2D);

public:
	enum ForwardAxis { FORWARD_X,
		FORWARD_Y };
	enum CollisionShapeType { COLLISION_CIRCLE,
		COLLISION_BOX };

	struct CollisionSlice {
		Vector2 center; // in the piece's space (after the fix transform)
		Vector2 half; // half extents (already scaled, before rotation)
		real_t radius = 1.0;
	};

private:
	bool enabled;

	Ref<PackedScene> scene;
	Ref<Texture> texture;
	Ref<Material> material_override;

	bool is_start_piece;
	bool is_end_piece;
	real_t weight;

	ForwardAxis forward_axis;
	real_t length;
	real_t gap;
	bool include_collision_in_length;
	bool align_to_line;

	real_t rotation_fix_degrees;
	Vector2 scale_fix;
	bool flip;
	Vector2 texture_offset;

	bool use_multimesh;
	bool add_collision;
	CollisionShapeType collision_shape;
	real_t collision_height_ratio;
	real_t collision_size_scale;

	// computed in prepare()
	Rect2 rect;
	bool has_col;
	CollisionSlice col;
	real_t ext_min;
	real_t ext_max;

	real_t _base_rotation() const;
	void _compute_extent();
	Vector2 _col_range() const;

protected:
	static void _bind_methods();
	String get_configuration_warning() const;

public:
	bool prepare();
	Transform2D base_transform() const;
	real_t piece_length() const; // computed length on the line
	Vector2 shift_vector() const;
	void apply_settings(Node *node) const;
	Ref<Shape2D> make_collision_shape() const;
	Transform2D collision_offset() const;

	bool has_collision() const { return has_col; }
	Vector2 get_texture_size() const { return texture.is_valid() ? texture->get_size() : Vector2(); }

	void set_enabled(bool v) { enabled = v; }
	bool is_enabled() const { return enabled; }
	void set_scene(const Ref<PackedScene> &v) {
		scene = v;
#ifdef TOOLS_ENABLED
		if (is_inside_tree()) update_configuration_warning();
#endif
	}
	Ref<PackedScene> get_scene() const { return scene; }
	void set_texture(const Ref<Texture> &v) {
		texture = v;
#ifdef TOOLS_ENABLED
		if (is_inside_tree()) update_configuration_warning();
#endif
	}
	Ref<Texture> get_texture() const { return texture; }
	void set_material_override(const Ref<Material> &v) { material_override = v; }
	Ref<Material> get_material_override() const { return material_override; }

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
	void set_align_to_line(bool v) { align_to_line = v; }
	bool is_align_to_line() const { return align_to_line; }

	void set_rotation_fix_degrees(real_t v) { rotation_fix_degrees = v; }
	real_t get_rotation_fix_degrees() const { return rotation_fix_degrees; }
	void set_scale_fix(const Vector2 &v) { scale_fix = v; }
	Vector2 get_scale_fix() const { return scale_fix; }
	void set_flip(bool v) { flip = v; }
	bool is_flip() const { return flip; }
	void set_texture_offset(const Vector2 &v) { texture_offset = v; }
	Vector2 get_texture_offset() const { return texture_offset; }

	void set_use_multimesh(bool v) { use_multimesh = v; }
	bool is_use_multimesh() const { return use_multimesh; }
	void set_add_collision(bool v) { add_collision = v; }
	bool is_add_collision() const { return add_collision; }
	void set_collision_shape(CollisionShapeType v) { collision_shape = v; }
	CollisionShapeType get_collision_shape() const { return collision_shape; }
	void set_collision_height_ratio(real_t v) { collision_height_ratio = v; }
	real_t get_collision_height_ratio() const { return collision_height_ratio; }
	void set_collision_size_scale(real_t v) { collision_size_scale = v; }
	real_t get_collision_size_scale() const { return collision_size_scale; }

	LineScatterPiece2D();
};

VARIANT_ENUM_CAST(LineScatterPiece2D::ForwardAxis);
VARIANT_ENUM_CAST(LineScatterPiece2D::CollisionShapeType);
#endif
