#include "MapIcon.h"
#include "Globals.h"

using namespace godot;

void MapIcon::_bind_methods() {
	ClassDB::bind_method(D_METHOD("get_path"), &MapIcon::get_path);
	ClassDB::bind_method(D_METHOD("set_path", "path"), &MapIcon::set_path);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "icon_path", PROPERTY_HINT_FILE, "*.svg,*.png"), "set_path", "get_path");

	ClassDB::bind_method(D_METHOD("get_name"), &MapIcon::get_name);
	ClassDB::bind_method(D_METHOD("set_name", "name"), &MapIcon::set_name);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "icon_name"), "set_name", "get_name");

	ClassDB::bind_method(D_METHOD("get_x"), &MapIcon::get_x);
	ClassDB::bind_method(D_METHOD("set_x", "x"), &MapIcon::set_x);
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "x"), "set_x", "get_x");

	ClassDB::bind_method(D_METHOD("get_y"), &MapIcon::get_y);
	ClassDB::bind_method(D_METHOD("set_y", "y"), &MapIcon::set_y);
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "y"), "set_y", "get_y");

	ClassDB::bind_method(D_METHOD("get_z"), &MapIcon::get_z);
	ClassDB::bind_method(D_METHOD("set_z", "z"), &MapIcon::set_z);
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "z"), "set_z", "get_z");
}

void MapIcon::_notification(int p_what) {
	switch (p_what) {
		case NOTIFICATION_READY:
			break;
	}
}

MapIcon::MapIcon() {
	this->iconPath = "";
	this->moveWaypoint = nullptr;
	name = "";
	x = 0.0f;
	y = 0.0f;
	z = 0.0f;
}

// calls default constructor first
MapIcon::MapIcon(String iconPath, String name) : MapIcon() {
	this->set_path(iconPath);
	this->name = name;
}

MapIcon::~MapIcon() {}

void MapIcon::_draw() {
	Vector2 s = get_scale();
	Vector2 inv_scale = Vector2(1.0f / s.x, 1.0f / s.y);

	draw_set_transform(Vector2(0, 0), -get_global_rotation(), inv_scale);

	Ref<Font> font = ThemeDB::get_singleton()->get_fallback_font();
	if (font.is_null())
		return;

	float x_offset = 0.0f;
	float y_offset = 0.0f;
	Ref<Texture2D> tex = get_texture();

	const float visual_width = 40.0f;
	const float visual_height = (tex.is_valid() && tex->get_width() > 0) ? (tex->get_height() * (visual_width / tex->get_width())) : 40.0f;

	if (is_centered()) {
		x_offset = visual_width / 2.0f;
		y_offset = visual_height / 2.0f;
	} else {
		x_offset = visual_width;
		y_offset = 0.0f;
	}

	if (this == GlobalManager::get_selected_target_vehicle()) {
		float padding = 5.0f;
		Rect2 selection_rect = Rect2(
				Vector2(-x_offset - padding / 2.0f, -y_offset - padding / 2.0f),
				Size2(visual_width + padding, visual_height + padding));

		Color orange = Color(1.0f, 0.5f, 0.0f);
		draw_rect(selection_rect, orange, false, 1.5f);

		if (this->moveWaypoint) {
			Ref<Texture2D> moveWaypointTex = this->moveWaypoint->get_texture();

			float move_visual_width = 40.0f;
			float move_visual_height = (moveWaypointTex.is_valid() && moveWaypointTex->get_width() > 0) ? (moveWaypointTex->get_height() * (move_visual_width / moveWaypointTex->get_width())) : 40.0f;

			Vector2 local_waypoint_pos = to_local(this->moveWaypoint->get_global_position());

			Rect2 move_selection_rect = Rect2(
					Vector2(local_waypoint_pos.x - (move_visual_width / 2.0f) - (padding / 2.0f),
							local_waypoint_pos.y - (move_visual_height / 2.0f) - (padding / 2.0f)),
					Size2(move_visual_width + padding, move_visual_height + padding));

			Color red = Color(1.0f, 0.0f, 0.0f);

			// Draw the hollow red box
			draw_rect(move_selection_rect, red, false, 1.5f);
			draw_line(Vector2(this->get_x(), this->get_y()), local_waypoint_pos, red, 1.5f, true);
		}
	}

	draw_multiline_string(font, Vector2(x_offset + 10.0f, -y_offset + 5.0f), get_display_content());
}

String MapIcon::get_display_content() {
	if (this->name.is_empty()) {
		return "";
	}

	return "Name: " + this->get_name();
}

void godot::MapIcon::force_redraw() {
	this->queue_redraw();
}

// Setters
void MapIcon::set_path(const String path) {
	this->iconPath = path;
	if (iconPath.is_empty())
		return;

	Ref<Texture2D> texture = ResourceLoader::get_singleton()->load(iconPath);
	if (texture.is_valid()) {
		set_texture(texture);
		Vector2 tex_size = texture->get_size();
		float target_width = 40.0f;

		if (tex_size.x > 0) {
			this->currentScaleFactor = target_width / tex_size.x;
			set_scale(Vector2(this->currentScaleFactor, this->currentScaleFactor));
			this->set_flip_h(true);
		}
	}
}

void MapIcon::set_name(const String name) {
	this->name = name;
	queue_redraw();
}

void MapIcon::set_x(float x) {
	this->x = x;
	Vector2 pos = get_position();
	pos.x = this->x;
	set_position(pos);
	queue_redraw();
}

void MapIcon::set_y(float p_y) {
	y = p_y;
	Vector2 pos = get_position();
	pos.y = y;
	set_position(pos);
	queue_redraw();
}

void MapIcon::set_z(float p_z) {
	z = p_z;
	queue_redraw();
}

void godot::MapIcon::set_speed(const uint16_t p_speed) {
	this->speed = p_speed;
	queue_redraw();
}

void godot::MapIcon::set_direction(const float p_direction) {
	set_rotation_degrees(p_direction);
	this->direction = p_direction;
}

// Getters
String MapIcon::get_path() { return iconPath; }
String MapIcon::get_name() { return name; }
float MapIcon::get_x() { return x; }
float MapIcon::get_y() { return y; }
float MapIcon::get_z() { return z; }

uint16_t godot::MapIcon::get_speed() {
	return this->speed;
}

float godot::MapIcon::get_direction() {
	return this->direction;
}

void godot::MapIcon::set_pitch(float newPitch) {
	this->pitch = newPitch;
}

float godot::MapIcon::get_pitch() {
	return this->pitch;
}

void godot::MapIcon::set_move_waypoint(MapIcon *waypoint) {
	if (this->moveWaypoint != nullptr && this->moveWaypoint != waypoint){
		this->moveWaypoint->queue_free();
	}
	this->moveWaypoint = waypoint;
}

MapIcon *godot::MapIcon::get_move_waypoint() {
	return this->moveWaypoint;
}