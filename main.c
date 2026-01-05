#include <allegro5/allegro5.h>
#include <allegro5/allegro_image.h>
#include "fader.h"

int main(int argc, char** argv)
{
	ALLEGRO_COLOR tint = al_map_rgba(0, 0, 0, 255);
	float speed = 2.0f;
	ALLEGRO_DISPLAY* display = NULL;
	ALLEGRO_BITMAP* bitmap = NULL;
	al_init();
	al_init_image_addon();

	display = al_create_display(800, 600);
	if (!display)
	{
		return -1;
	}

	al_clear_to_color(tint);
	al_flip_display();
	
	bitmap = al_load_bitmap("harmon.png");
	if (!bitmap) 
	{
		al_destroy_display(display);
		return -1;
	}

	fade_in_bitmap(bitmap, tint, speed);
	al_rest(2.0);
	fade_out_bitmap(bitmap, tint, speed);
	al_destroy_bitmap(bitmap);
	al_destroy_display(display);
	return 0;
}
