#include <allegro5/allegro5.h>
#include <allegro5/allegro_image.h>
#include "fader.h"

int main(int argc, char** argv)
{
	al_init();
	al_init_image_addon();
	ALLEGRO_DISPLAY* display = al_create_display(800, 600);
	ALLEGRO_BITMAP* bitmap = al_load_bitmap("harmon.png");
	if (!display || !bitmap) {
		return -1;
	}
	ALLEGRO_COLOR tint = al_map_rgba(0, 0, 64, 255);
	float speed = 1.0f;
	fade_in_bitmap(bitmap, display, tint, speed);
	al_rest(2.0);
	fade_out_bitmap(bitmap, display, tint, speed);
	al_destroy_bitmap(bitmap);
	al_destroy_display(display);
	return 0;
}
