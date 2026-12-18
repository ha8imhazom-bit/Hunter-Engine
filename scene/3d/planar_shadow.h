#ifndef PLANAR_SHADOW_H
#define PLANAR_SHADOW_H

#include "core/map.h"
#include "scene/3d/mesh_instance.h"
#include "scene/3d/spatial.h"
#include "scene/resources/material.h"
#include "scene/resources/mesh.h"
#include "scene/resources/shader.h"

// A cheap fake shadow: a simplified copy of the object (convex hull or box) is flattened onto the
// ground along the light direction and drawn as one dark, transparent shape. No shadow map.
// Put it as a child of the object that should cast the shadow.

#define PSH_PROP(m_type, m_name)                                \
	void set_##m_name(m_type p_value) { m_name = p_value; } \
	m_type get_##m_name() const { return m_name; }
#define PSH_PROP_R(m_type, m_name)                                    \
	void set_##m_name(const m_type &p_value) { m_name = p_value; } \
	m_type get_##m_name() const { return m_name; }
#define PSH_BOOL(m_name)                                      \
	void set_##m_name(bool p_value) { m_name = p_value; } \
	bool is_##m_name() const { return m_name; }

class PlanarShadow : public Spatial {
	GDCLASS(PlanarShadow, Spatial);

public:
	enum ShapeMode {
		SHAPE_HULL, // convex hull of the target's meshes (default)
		SHAPE_BOX, // bounding box of the target's meshes
		SHAPE_PROXY, // MeshInstance children of this node (you draw the simple shapes yourself)
	};

	enum LightMode {
		LIGHT_DOWN, // straight down
		LIGHT_FIXED, // a direction you type
		LIGHT_NODE, // follows another node (its -Z axis, like a DirectionalLight)
	};

private:
	// ---- target / look ----
	NodePath target;
	ShapeMode shape_mode;
	Color shadow_color; // the alpha is the maximum darkness of ONE shadow
	float y_offset;

	// ---- light ----
	LightMode light_mode;
	Vector3 light_direction;
	NodePath light_node;
	bool hide_without_light;
	float min_light_angle_deg;
	float light_smooth_speed;
	float max_length;

	// ---- ground ----
	uint32_t ground_mask;
	float ray_up;
	float ray_down;
	float update_interval;
	float ground_smooth_speed;

	// ---- height fade ----
	float fade_start_height;
	float fade_end_height;
	float min_scale;
	float fade_speed;

	// ---- walls ----
	bool wall_clamp;
	uint32_t wall_mask;
	float wall_margin;

	// ---- internal state ----
	MeshInstance *_mi;
	Ref<ArrayMesh> _mesh;
	Ref<ShaderMaterial> _material;
	AABB _aabb_local; // in this node's space
	Vector3 _center_local;

	bool _light_init;
	Vector3 _light_cur;

	float _timer;
	bool _has_ground;
	bool _ground_init;
	Vector3 _ground_pt_t, _ground_pt;
	Vector3 _ground_n_t, _ground_n;
	float _wall_len_t, _wall_len_cur;
	float _alpha;

	static Ref<Shader> _shared_shader;

	Node *_get_target_node() const;
	void _collect_points(Node *p_node, const Transform &p_to_local, bool p_is_root, Vector<Vector3> &r_pts) const;
	void _add_mesh_points(MeshInstance *p_mi, const Transform &p_to_local, Vector<Vector3> &r_pts) const;
	void _commit_mesh(const PoolVector<Vector3> &p_v, const PoolVector<Vector3> &p_n);
	bool _build_hull_mesh(const Vector<Vector3> &p_pts);
	void _build_box_mesh(const AABB &p_box);
	Vector3 _target_light_dir(bool &r_light_on) const;
	void _cast_rays(const Vector3 &p_center, float p_bottom_y, float p_top_y, float p_radius, const Transform &p_gx);
	void _update(float p_delta);
	void _push_params(float p_shrink);

protected:
	void _notification(int p_what);
	static void _bind_methods();

public:
	void set_target(const NodePath &p_target) {
		target = p_target;
		rebuild(); // the simple shape depends on the target
	}
	NodePath get_target() const { return target; }
	PSH_PROP_R(Color, shadow_color)
	PSH_PROP(float, y_offset)
	PSH_PROP(LightMode, light_mode)
	PSH_PROP_R(Vector3, light_direction)
	PSH_PROP_R(NodePath, light_node)
	PSH_BOOL(hide_without_light)
	PSH_PROP(float, min_light_angle_deg)
	PSH_PROP(float, light_smooth_speed)
	PSH_PROP(float, max_length)
	PSH_PROP(uint32_t, ground_mask)
	PSH_PROP(float, ray_up)
	PSH_PROP(float, ray_down)
	PSH_PROP(float, update_interval)
	PSH_PROP(float, ground_smooth_speed)
	PSH_PROP(float, fade_start_height)
	PSH_PROP(float, fade_end_height)
	PSH_PROP(float, min_scale)
	PSH_PROP(float, fade_speed)
	PSH_BOOL(wall_clamp)
	PSH_PROP(uint32_t, wall_mask)
	PSH_PROP(float, wall_margin)

	void set_shape_mode(ShapeMode p_mode);
	ShapeMode get_shape_mode() const { return shape_mode; }

	void rebuild();
	static void cleanup_shader();

	PlanarShadow();
};

VARIANT_ENUM_CAST(PlanarShadow::ShapeMode);
VARIANT_ENUM_CAST(PlanarShadow::LightMode);

#endif // PLANAR_SHADOW_H
