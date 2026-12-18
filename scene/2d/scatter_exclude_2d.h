#ifndef SCATTER_EXCLUDE_2D_H
#define SCATTER_EXCLUDE_2D_H

#include "scene/2d/node_2d.h"

class ScatterExclude2D : public Node2D {
	GDCLASS(ScatterExclude2D, Node2D);

public:
	enum ZoneShape { BOX, CIRCLE };

private:
	ZoneShape shape;
	Vector2 size;
	real_t radius;
	real_t margin;
	Array only_items;

	Transform2D _inv;

	void _set_shape_int(int v);
	int _get_shape_int() const { return (int)shape; }
	void _set_size_ui(const Vector2 &v);
	Vector2 _get_size_ui() const { return size; }
	void _set_radius_ui(real_t v);
	real_t _get_radius_ui() const { return radius; }
	void _set_margin_ui(real_t v);
	real_t _get_margin_ui() const { return margin; }
	void _set_only_items(const Array &v);
	Array _get_only_items() const { return only_items; }

protected:
	static void _bind_methods();
	void _notification(int p_what);

public:
	void prepare();
	bool blocks(const Vector2 &world_pos, const String &item_name, real_t extra = 0.0) const;

	ScatterExclude2D();
};

VARIANT_ENUM_CAST(ScatterExclude2D::ZoneShape);
#endif
