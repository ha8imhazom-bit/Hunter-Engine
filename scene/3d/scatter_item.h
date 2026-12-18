#ifndef SCATTER_ITEM_H
#define SCATTER_ITEM_H

#include "scene/3d/spatial.h"
#include "scene/resources/packed_scene.h"
#include "scene/resources/mesh.h"
#include "scene/resources/material.h"
#include "scene/resources/shape.h"
#include "scene/resources/box_shape.h"
#include "scene/resources/cylinder_shape.h"
#include "modules/opensimplex/open_simplex_noise.h"

class ScatterItem : public Spatial {
	GDCLASS(ScatterItem, Spatial);

public:
	enum Distribution { RANDOM, GRID_JITTER, CLUSTERS };
	enum CollisionShapeType { CYLINDER, BOX };

	struct VariantData {
		Ref<PackedScene> scene;
		Ref<Mesh> mesh;
		AABB aabb;
		int verts = 0;
		bool has_col = false;
		Vector3 col_center;
		Vector2 col_half;
		real_t col_height = 0.0;
		bool col_cylinder = true;
	};

private:
	bool enabled;
	Array scenes;
	Array meshes;
	bool no_repeat_variants;
	bool use_multimesh;
	Vector3 mesh_rotation_degrees;
	Vector3 mesh_scale;
	bool add_collision;
	CollisionShapeType collision_shape;
	real_t collision_height;
	real_t collision_size_scale;
	Ref<Material> material_override;
	bool cast_shadows;
	real_t draw_distance;

	Distribution distribution;
	int count;
	int search_effort;
	real_t grid_spacing;
	real_t grid_jitter;
	int cluster_count;
	real_t cluster_radius;

	real_t footprint_radius;
	real_t extra_spacing;
	bool avoid_other_items;

	real_t scale_min;
	real_t scale_max;
	Vector2 y_stretch;
	bool random_yaw;
	real_t align_to_normal;
	real_t random_tilt_deg;
	bool snap_bottom_to_surface;
	real_t y_offset;
	String surface_name;

	real_t max_slope_deg;
	real_t min_height;
	real_t max_height;

	bool use_noise;
	real_t noise_period;
	real_t noise_threshold;
	int noise_seed_offset;
	bool use_density_mask;

	Ref<OpenSimplexNoise> _noise;

protected:
	static void _bind_methods();
	String get_configuration_warning() const;

public:
	void prepare(int base_seed);
	bool passes_noise(const Vector3 &world_pos) const;

	Vector<VariantData> build_variants();
	Transform mesh_base_transform() const;
	Ref<Shape> make_collision_shape(const VariantData &v) const;
	void apply_settings(Node *node);

	bool is_enabled() const { return enabled; }
	real_t get_footprint_radius() const { return footprint_radius; }
	real_t get_extra_spacing() const { return extra_spacing; }
	bool is_avoid_other_items() const { return avoid_other_items; }
	int get_count() const { return count; }
	int get_search_effort() const { return search_effort; }
	Distribution get_distribution() const { return distribution; }
	int get_cluster_count() const { return cluster_count; }
	real_t get_cluster_radius() const { return cluster_radius; }
	real_t get_grid_spacing() const { return grid_spacing; }
	real_t get_grid_jitter() const { return grid_jitter; }
	bool is_use_density_mask() const { return use_density_mask; }
	bool is_no_repeat_variants() const { return no_repeat_variants; }
	bool is_use_multimesh() const { return use_multimesh; }
	bool is_add_collision() const { return add_collision; }
	String get_surface_name() const { return surface_name; }
	real_t get_min_height() const { return min_height; }
	real_t get_max_height() const { return max_height; }
	real_t get_max_slope_deg() const { return max_slope_deg; }
	real_t get_scale_min() const { return scale_min; }
	real_t get_scale_max() const { return scale_max; }
	Vector2 get_y_stretch() const { return y_stretch; }
	bool is_random_yaw() const { return random_yaw; }
	real_t get_align_to_normal() const { return align_to_normal; }
	real_t get_random_tilt_deg() const { return random_tilt_deg; }
	bool is_snap_bottom_to_surface() const { return snap_bottom_to_surface; }
	real_t get_y_offset() const { return y_offset; }
	bool is_cast_shadows() const { return cast_shadows; }
	real_t get_draw_distance() const { return draw_distance; }
	Ref<Material> get_material_override() const { return material_override; }
	CollisionShapeType get_collision_shape() const { return collision_shape; }
	real_t get_collision_height() const { return collision_height; }
	real_t get_collision_size_scale() const { return collision_size_scale; }
	Vector3 get_mesh_rotation_degrees() const { return mesh_rotation_degrees; }
	Vector3 get_mesh_scale() const { return mesh_scale; }

	// setters
	void set_enabled(bool v) { enabled = v; }
	void set_scenes(const Array &v) {
		scenes = v;
#ifdef TOOLS_ENABLED
		if (is_inside_tree()) update_configuration_warning();
#endif
	}
	Array get_scenes() const { return scenes; }
	void set_meshes(const Array &v) {
		meshes = v;
#ifdef TOOLS_ENABLED
		if (is_inside_tree()) update_configuration_warning();
#endif
	}
	Array get_meshes() const { return meshes; }
	void set_no_repeat_variants(bool v) { no_repeat_variants = v; }
	void set_use_multimesh(bool v) { use_multimesh = v; }
	void set_mesh_rotation_degrees(const Vector3 &v) { mesh_rotation_degrees = v; }
	void set_mesh_scale(const Vector3 &v) { mesh_scale = v; }
	void set_add_collision(bool v) { add_collision = v; }
	void set_collision_shape(CollisionShapeType v) { collision_shape = v; }
	void set_collision_height(real_t v) { collision_height = v; }
	void set_collision_size_scale(real_t v) { collision_size_scale = v; }
	void set_material_override(const Ref<Material> &v) { material_override = v; }
	void set_cast_shadows(bool v) { cast_shadows = v; }
	void set_draw_distance(real_t v) { draw_distance = v; }
	void set_distribution(Distribution v) { distribution = v; }
	void set_count(int v) { count = v; }
	void set_search_effort(int v) { search_effort = v; }
	void set_grid_spacing(real_t v) { grid_spacing = v; }
	void set_grid_jitter(real_t v) { grid_jitter = v; }
	void set_cluster_count(int v) { cluster_count = v; }
	void set_cluster_radius(real_t v) { cluster_radius = v; }
	void set_footprint_radius(real_t v) { footprint_radius = v; }
	void set_extra_spacing(real_t v) { extra_spacing = v; }
	void set_avoid_other_items(bool v) { avoid_other_items = v; }
	void set_scale_min(real_t v) { scale_min = v; }
	void set_scale_max(real_t v) { scale_max = v; }
	void set_y_stretch(const Vector2 &v) { y_stretch = v; }
	void set_random_yaw(bool v) { random_yaw = v; }
	void set_align_to_normal(real_t v) { align_to_normal = v; }
	void set_random_tilt_deg(real_t v) { random_tilt_deg = v; }
	void set_snap_bottom_to_surface(bool v) { snap_bottom_to_surface = v; }
	void set_y_offset(real_t v) { y_offset = v; }
	void set_surface_name(const String &v) { surface_name = v; }
	void set_max_slope_deg(real_t v) { max_slope_deg = v; }
	void set_min_height(real_t v) { min_height = v; }
	void set_max_height(real_t v) { max_height = v; }
	void set_use_noise(bool v) { use_noise = v; }
	bool is_use_noise() const { return use_noise; }
	void set_noise_period(real_t v) { noise_period = v; }
	real_t get_noise_period() const { return noise_period; }
	void set_noise_threshold(real_t v) { noise_threshold = v; }
	real_t get_noise_threshold() const { return noise_threshold; }
	void set_noise_seed_offset(int v) { noise_seed_offset = v; }
	int get_noise_seed_offset() const { return noise_seed_offset; }
	void set_use_density_mask(bool v) { use_density_mask = v; }

	ScatterItem();
};

VARIANT_ENUM_CAST(ScatterItem::Distribution);
VARIANT_ENUM_CAST(ScatterItem::CollisionShapeType);
#endif
