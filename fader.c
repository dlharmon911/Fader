#include <allegro5/allegro5.h>
#include "fader.h"

typedef struct SIZE
{
	float width;
	float height;
} SIZE;

static float abs_f(float value)
{
	return (value < 0.0f) ? -value : value;
}

static void do_fade(ALLEGRO_BITMAP* bitmap, ALLEGRO_DISPLAY* display, ALLEGRO_COLOR tint, float speed, bool in)
{
	float segment = abs_f(speed) / (float)FADER_SEGMENT_DIVISIONS;
	SIZE bsize = { (float)al_get_bitmap_width(bitmap), (float)al_get_bitmap_height(bitmap) };
	SIZE dsize = { (float)al_get_display_width(display), (float)al_get_display_height(display) };
	ALLEGRO_COLOR color = { 0.0f, 0.0f, 0.0f, 0.0f };

	for (size_t i = 0; i < FADER_SEGMENT_DIVISIONS; ++i)
	{
		float p = (float)i;

		if (!in)
		{
			p = (float)(FADER_SEGMENT_DIVISIONS - i);
		}

		color.r = color.g = color.b = color.a = p / (float)FADER_SEGMENT_DIVISIONS;
		al_clear_to_color(tint);
		al_draw_tinted_scaled_bitmap(bitmap, color, 0.0f, 0.0f, bsize.width, bsize.height, 0.0f, 0.0f, dsize.width, dsize.height, 0);

		al_flip_display();
		al_rest(segment);
	}
}

void fade_in_bitmap(ALLEGRO_BITMAP* bitmap, ALLEGRO_DISPLAY* display, ALLEGRO_COLOR tint, float speed)
{
	do_fade(bitmap, display, tint, speed, true);
}

void fade_out_bitmap(ALLEGRO_BITMAP* bitmap, ALLEGRO_DISPLAY* display, ALLEGRO_COLOR tint, float speed)
{
	do_fade(bitmap, display, tint, speed, false);
}

void fade_in_display(ALLEGRO_DISPLAY* display, ALLEGRO_COLOR tint, float speed)
{
	ALLEGRO_BITMAP* clone = al_clone_bitmap(al_get_backbuffer(display));

	if (clone)
	{
		do_fade(clone, display, tint, speed, true);
		al_destroy_bitmap(clone);
	}
}

void fade_out_display(ALLEGRO_DISPLAY* display, ALLEGRO_COLOR tint, float speed)
{
	ALLEGRO_BITMAP* clone = al_clone_bitmap(al_get_backbuffer(display));

	if (clone)
	{
		do_fade(clone, display, tint, speed, false);
		al_destroy_bitmap(clone);
	}
}

void fade_across_bitmap(ALLEGRO_BITMAP* a, ALLEGRO_BITMAP* b, ALLEGRO_COLOR tint, float speed)
{
	fade_out_bitmap(a, al_get_current_display(), tint, speed * 0.5f);
	fade_in_bitmap(b, al_get_current_display(), tint, speed * 0.5f);
}
