#include "scatter_item_2d.h"
#include "scene/2d/sprite.h"

void ScatterItem2D::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_enabled", "v"), &ScatterItem2D::set_enabled);
	ClassDB::bind_method(D_METHOD("is_enabled"), &ScatterItem2D::is_enabled);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "enabled"), "set_enabled", "is_enabled");

	ClassDB::bind_method(D_METHOD("set_scenes", "v"), &ScatterItem2D::set_scenes);
	ClassDB::bind_method(D_METHOD("get_scenes"), &ScatterItem2D::get_scenes);
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "scenes", PROPERTY_HINT_TYPE_STRING, "17/17:PackedScene"), "set_scenes", "get_scenes");

	ClassDB::bind_method(D_METHOD("set_textures", "v"), &ScatterItem2D::set_textures);
	ClassDB::bind_method(D_METHOD("get_textures"), &ScatterItem2D::get_textures);
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "textures", PROPERTY_HINT_TYPE_STRING, "17/17:Texture"), "set_textures", "get_textures");

	ClassDB::bind_method(D_METHOD("set_no_repeat_variants", "v"), &ScatterItem2D::set_no_repeat_variants);
	ClassDB::bind_method(D_METHOD("is_no_repeat_variants"), &ScatterItem2D::is_no_repeat_variants);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "no_repeat_variants"), "set_no_repeat_variants", "is_no_repeat_variants");

	ClassDB::bind_method(D_METHOD("set_use_multimesh", "v"), &ScatterItem2D::set_use_multimesh);
	ClassDB::bind_method(D_METHOD("is_use_multimesh"), &ScatterItem2D::is_use_multimesh);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "use_multimesh"), "set_use_multimesh", "is_use_multimesh");

	ClassDB::bind_method(D_METHOD("set_texture_offset", "v"), &ScatterItem2D::set_texture_offset);
	ClassDB::bind_method(D_METHOD("get_texture_offset"), &ScatterItem2D::get_texture_offset);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "texture_offset"), "set_texture_offset", "get_texture_offset");

	ClassDB::bind_method(D_METHOD("set_texture_scale", "v"), &ScatterItem2D::set_texture_scale);
	ClassDB::bind_method(D_METHOD("get_texture_scale"), &ScatterItem2D::get_texture_scale);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "texture_scale"), "set_texture_scale", "get_texture_scale");

	ClassDB::bind_method(D_METHOD("set_texture_rotation_degrees", "v"), &ScatterItem2D::set_texture_rotation_degrees);
	ClassDB::bind_method(D_METHOD("get_texture_rotation_degrees"), &ScatterItem2D::get_texture_rotation_degrees);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "texture_rotation_degrees"), "set_texture_rotation_degrees", "get_texture_rotation_degrees");

	ClassDB::bind_method(D_METHOD("set_add_collision", "v"), &ScatterItem2D::set_add_collision);
	ClassDB::bind_method(D_METHOD("is_add_collision"), &ScatterItem2D::is_add_collision);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "add_collision"), "set_add_collision", "is_add_collision");

	ClassDB::bind_method(D_METHOD("set_collision_shape", "v"), &ScatterItem2D::set_collision_shape);
	ClassDB::bind_method(D_METHOD("get_collision_shape"), &ScatterItem2D::get_collision_shape);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "collision_shape", PROPERTY_HINT_ENUM, "Circle,Box"), "set_collision_shape", "get_collision_shape");

	ClassDB::bind_method(D_METHOD("set_collision_height_ratio", "v"), &ScatterItem2D::set_collision_height_ratio);
	ClassDB::bind_method(D_METHOD("get_collision_height_ratio"), &ScatterItem2D::get_collision_height_ratio);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "collision_height_ratio", PROPERTY_HINT_RANGE, "0.02,1,0.01"), "set_collision_height_ratio", "get_collision_height_ratio");

	ClassDB::bind_method(D_METHOD("set_collision_size_scale", "v"), &ScatterItem2D::set_collision_size_scale);
	ClassDB::bind_method(D_METHOD("get_collision_size_scale"), &ScatterItem2D::get_collision_size_scale);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "collision_size_scale"), "set_collision_size_scale", "get_collision_size_scale");

	ClassDB::bind_method(D_METHOD("set_material_override", "v"), &ScatterItem2D::set_material_override);
	ClassDB::bind_method(D_METHOD("get_material_override"), &ScatterItem2D::get_material_override);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "material_override", PROPERTY_HINT_RESOURCE_TYPE, "Material"), "set_material_override", "get_material_override");

	ClassDB::bind_method(D_METHOD("set_distribution", "v"), &ScatterItem2D::set_distribution);
	ClassDB::bind_method(D_METHOD("get_distribution"), &ScatterItem2D::get_distribution);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "distribution", PROPERTY_HINT_ENUM, "Random,GridJitter,Clusters"), "set_distribution", "get_distribution");

	ClassDB::bind_method(D_METHOD("set_count", "v"), &ScatterItem2D::set_count);
	ClassDB::bind_method(D_METHOD("get_count"), &ScatterItem2D::get_count);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "count"), "set_count", "get_count");

	ClassDB::bind_method(D_METHOD("set_search_effort", "v"), &ScatterItem2D::set_search_effort);
	ClassDB::bind_method(D_METHOD("get_search_effort"), &ScatterItem2D::get_search_effort);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "search_effort"), "set_search_effort", "get_search_effort");

	ClassDB::bind_method(D_METHOD("set_grid_spacing", "v"), &ScatterItem2D::set_grid_spacing);
	ClassDB::bind_method(D_METHOD("get_grid_spacing"), &ScatterItem2D::get_grid_spacing);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "grid_spacing"), "set_grid_spacing", "get_grid_spacing");

	ClassDB::bind_method(D_METHOD("set_grid_jitter", "v"), &ScatterItem2D::set_grid_jitter);
	ClassDB::bind_method(D_METHOD("get_grid_jitter"), &ScatterItem2D::get_grid_jitter);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "grid_jitter"), "set_grid_jitter", "get_grid_jitter");

	ClassDB::bind_method(D_METHOD("set_cluster_count", "v"), &ScatterItem2D::set_cluster_count);
	ClassDB::bind_method(D_METHOD("get_cluster_count"), &ScatterItem2D::get_cluster_count);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "cluster_count"), "set_cluster_count", "get_cluster_count");

	ClassDB::bind_method(D_METHOD("set_cluster_radius", "v"), &ScatterItem2D::set_cluster_radius);
	ClassDB::bind_method(D_METHOD("get_cluster_radius"), &ScatterItem2D::get_cluster_radius);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "cluster_radius"), "set_cluster_radius", "get_cluster_radius");

	ClassDB::bind_method(D_METHOD("set_footprint_radius", "v"), &ScatterItem2D::set_footprint_radius);
	ClassDB::bind_method(D_METHOD("get_footprint_radius"), &ScatterItem2D::get_footprint_radius);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "footprint_radius"), "set_footprint_radius", "get_footprint_radius");

	ClassDB::bind_method(D_METHOD("set_extra_spacing", "v"), &ScatterItem2D::set_extra_spacing);
	ClassDB::bind_method(D_METHOD("get_extra_spacing"), &ScatterItem2D::get_extra_spacing);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "extra_spacing"), "set_extra_spacing", "get_extra_spacing");

	ClassDB::bind_method(D_METHOD("set_avoid_other_items", "v"), &ScatterItem2D::set_avoid_other_items);
	ClassDB::bind_method(D_METHOD("is_avoid_other_items"), &ScatterItem2D::is_avoid_other_items);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "avoid_other_items"), "set_avoid_other_items", "is_avoid_other_items");

	ClassDB::bind_method(D_METHOD("set_scale_min", "v"), &ScatterItem2D::set_scale_min);
	ClassDB::bind_method(D_METHOD("get_scale_min"), &ScatterItem2D::get_scale_min);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "scale_min"), "set_scale_min", "get_scale_min");

	ClassDB::bind_method(D_METHOD("set_scale_max", "v"), &ScatterItem2D::set_scale_max);
	ClassDB::bind_method(D_METHOD("get_scale_max"), &ScatterItem2D::get_scale_max);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "scale_max"), "set_scale_max", "get_scale_max");

	ClassDB::bind_method(D_METHOD("set_y_stretch", "v"), &ScatterItem2D::set_y_stretch);
	ClassDB::bind_method(D_METHOD("get_y_stretch"), &ScatterItem2D::get_y_stretch);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "y_stretch"), "set_y_stretch", "get_y_stretch");

	ClassDB::bind_method(D_METHOD("set_random_rotation_deg", "v"), &ScatterItem2D::set_random_rotation_deg);
	ClassDB::bind_method(D_METHOD("get_random_rotation_deg"), &ScatterItem2D::get_random_rotation_deg);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "random_rotation_deg", PROPERTY_HINT_RANGE, "0,180,0.1"), "set_random_rotation_deg", "get_random_rotation_deg");

	ClassDB::bind_method(D_METHOD("set_random_flip_h", "v"), &ScatterItem2D::set_random_flip_h);
	ClassDB::bind_method(D_METHOD("is_random_flip_h"), &ScatterItem2D::is_random_flip_h);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "random_flip_h"), "set_random_flip_h", "is_random_flip_h");

	ClassDB::bind_method(D_METHOD("set_surface_name", "v"), &ScatterItem2D::set_surface_name);
	ClassDB::bind_method(D_METHOD("get_surface_name"), &ScatterItem2D::get_surface_name);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "surface_name"), "set_surface_name", "get_surface_name");

	ClassDB::bind_method(D_METHOD("set_use_noise", "v"), &ScatterItem2D::set_use_noise);
	ClassDB::bind_method(D_METHOD("is_use_noise"), &ScatterItem2D::is_use_noise);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "use_noise"), "set_use_noise", "is_use_noise");

	ClassDB::bind_method(D_METHOD("set_noise_period", "v"), &ScatterItem2D::set_noise_period);
	ClassDB::bind_method(D_METHOD("get_noise_period"), &ScatterItem2D::get_noise_period);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "noise_period"), "set_noise_period", "get_noise_period");

	ClassDB::bind_method(D_METHOD("set_noise_threshold", "v"), &ScatterItem2D::set_noise_threshold);
	ClassDB::bind_method(D_METHOD("get_noise_threshold"), &ScatterItem2D::get_noise_threshold);
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "noise_threshold"), "set_noise_threshold", "get_noise_threshold");

	ClassDB::bind_method(D_METHOD("set_noise_seed_offset", "v"), &ScatterItem2D::set_noise_seed_offset);
	ClassDB::bind_method(D_METHOD("get_noise_seed_offset"), &ScatterItem2D::get_noise_seed_offset);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "noise_seed_offset"), "set_noise_seed_offset", "get_noise_seed_offset");

	ClassDB::bind_method(D_METHOD("set_use_density_mask", "v"), &ScatterItem2D::set_use_density_mask);
	ClassDB::bind_method(D_METHOD("is_use_density_mask"), &ScatterItem2D::is_use_density_mask);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "use_density_mask"), "set_use_density_mask", "is_use_density_mask");
}

void ScatterItem2D::prepare(int base_seed) {
	if (use_noise) {
		_noise = Ref<OpenSimplexNoise>(memnew(OpenSimplexNoise()));
		_noise->set_seed(base_seed + noise_seed_offset);
		_noise->set_period(MAX(noise_period, 0.1));
		_noise->set_octaves(2);
	} else {
		_noise = Ref<OpenSimplexNoise>();
	}
}

bool ScatterItem2D::passes_noise(const Vector2 &world_pos) const {
	if (_noise.is_null()) return true;
	return _noise->get_noise_2d(world_pos.x, world_pos.y) > noise_threshold;
}

String ScatterItem2D::get_configuration_warning() const {
	if (scenes.empty() && textures.empty()) {
		return "Add a scene (.tscn) in 'scenes' or a Texture in 'textures'.";
	}
	return "";
}

Transform2D ScatterItem2D::base_transform() const {
	Transform2D t;
	t.set_rotation_and_scale(Math::deg2rad(texture_rotation_degrees), texture_scale);
	t.elements[2] = texture_offset;
	return t;
}

static void _collect_rec_2d(Node *node, const Transform2D &parent_xf, bool is_root, Rect2 &out_box, bool &has_box, int &cost) {
	Transform2D xf = parent_xf;
	if (!is_root) {
		Node2D *n2 = Object::cast_to<Node2D>(node);
		if (n2) xf = parent_xf * n2->get_transform();
	}
	Sprite *sp = Object::cast_to<Sprite>(node);
	if (sp && sp->get_texture().is_valid()) {
		cost++;
		Rect2 b = xf.xform(sp->get_rect());
		if (has_box) {
			out_box = out_box.merge(b);
		} else {
			out_box = b;
			has_box = true;
		}
	}
	for (int i = 0; i < node->get_child_count(); i++) {
		_collect_rec_2d(node->get_child(i), xf, false, out_box, has_box, cost);
	}
}

Vector<ScatterItem2D::VariantData> ScatterItem2D::build_variants() {
	Vector<VariantData> out;

	for (int i = 0; i < scenes.size(); i++) {
		Ref<PackedScene> sc = scenes[i];
		if (sc.is_null()) continue;
		Node *inst = sc->instance();
		if (!inst) continue;
		if (!Object::cast_to<Node2D>(inst)) {
			WARN_PRINT("ScatterItem2D: scene root must be Node2D.");
			memdelete(inst);
			continue;
		}
		Rect2 box;
		bool has_box = false;
		int cost = 0;
		_collect_rec_2d(inst, Transform2D(), true, box, has_box, cost);
		memdelete(inst);

		VariantData v;
		v.scene = sc;
		v.size = has_box ? box.size : Vector2(1, 1);
		v.cost = MAX(cost, 1);
		out.push_back(v);
	}

	Vector2 abs_sc(Math::abs(texture_scale.x), Math::abs(texture_scale.y));
	for (int i = 0; i < textures.size(); i++) {
		Ref<Texture> t = textures[i];
		if (t.is_null()) continue;
		Vector2 ts = t->get_size();

		VariantData v;
		v.texture = t;
		v.size = ts * abs_sc;
		v.cost = int(MAX(1.0, ts.x * ts.y / 1024.0));
		if (add_collision) {
			// a slice at the BOTTOM of the texture (trunk / base), in the texture's centered local space (y is down)
			real_t ratio = CLAMP(collision_height_ratio, 0.02, 1.0);
			real_t hw = MAX(ts.x * 0.5 * collision_size_scale, 0.5);
			real_t hh = MAX(ts.y * ratio * 0.5, 0.5);
			Vector2 center(0.0, ts.y * 0.5 - hh);
			v.has_col = true;
			v.col_center = base_transform().xform(center);
			v.col_half = Vector2(hw * abs_sc.x, hh * abs_sc.y);
		}
		out.push_back(v);
	}
	return out;
}

Ref<Shape2D> ScatterItem2D::make_collision_shape(const VariantData &v) const {
	if (!v.has_col) return Ref<Shape2D>();
	if (collision_shape == BOX) {
		Ref<RectangleShape2D> r = memnew(RectangleShape2D());
		r->set_extents(v.col_half);
		return r;
	}
	Ref<CircleShape2D> c = memnew(CircleShape2D());
	c->set_radius(MAX(v.col_half.x, v.col_half.y));
	return c;
}

void ScatterItem2D::apply_settings(Node *node) {
	if (!node) return;
	CanvasItem *ci = Object::cast_to<CanvasItem>(node);
	if (ci && material_override.is_valid()) {
		ci->set_material(material_override);
	}
	for (int i = 0; i < node->get_child_count(); i++) {
		apply_settings(node->get_child(i));
	}
}

ScatterItem2D::ScatterItem2D() {
	enabled = true;
	no_repeat_variants = false;
	use_multimesh = false;
	texture_offset = Vector2(0, 0);
	texture_scale = Vector2(1, 1);
	texture_rotation_degrees = 0.0;
	add_collision = false;
	collision_shape = CIRCLE;
	collision_height_ratio = 0.25;
	collision_size_scale = 0.5;
	distribution = RANDOM;
	count = 200;
	search_effort = 30;
	grid_spacing = 64.0;
	grid_jitter = 0.8;
	cluster_count = 10;
	cluster_radius = 120.0;
	footprint_radius = 16.0;
	extra_spacing = 0.0;
	avoid_other_items = true;
	scale_min = 0.8;
	scale_max = 1.3;
	y_stretch = Vector2(1.0, 1.0);
	random_rotation_deg = 0.0;
	random_flip_h = false;
	surface_name = "";
	use_noise = false;
	noise_period = 200.0;
	noise_threshold = 0.0;
	noise_seed_offset = 0;
	use_density_mask = true;
}
