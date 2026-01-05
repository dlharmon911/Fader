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

void fade_bitmap_percent(ALLEGRO_BITMAP* bitmap, ALLEGRO_COLOR tint, float percent)
{
	ALLEGRO_BITMAP* target = al_get_target_bitmap();
	SIZE bsize = { (float)al_get_bitmap_width(bitmap), (float)al_get_bitmap_height(bitmap) };
	SIZE dsize = { (float)al_get_bitmap_width(target), (float)al_get_bitmap_height(target) };
	ALLEGRO_COLOR color = { 0.0f, 0.0f, 0.0f, 0.0f };

	color.r = color.g = color.b = color.a = percent;
	al_clear_to_color(tint);
	al_draw_tinted_scaled_bitmap(bitmap, color, 0.0f, 0.0f, bsize.width, bsize.height, 0.0f, 0.0f, dsize.width, dsize.height, 0);
	al_flip_display();
}

static void do_fade(ALLEGRO_BITMAP* bitmap, ALLEGRO_COLOR tint, float speed, bool in)
{
	float segment = abs_f(speed) / (float)FADER_SEGMENT_DIVISIONS;

	for (size_t i = 0; i < FADER_SEGMENT_DIVISIONS; ++i)
	{
		float p = (float)i;

		if (!in)
		{
			p = (float)(FADER_SEGMENT_DIVISIONS - i);
		}

		fade_bitmap_percent(bitmap, tint, p / (float)FADER_SEGMENT_DIVISIONS);
		al_rest(segment);
	}
}

void fade_in_bitmap(ALLEGRO_BITMAP* bitmap, ALLEGRO_COLOR tint, float speed)
{
	do_fade(bitmap, tint, speed, true);
}

void fade_out_bitmap(ALLEGRO_BITMAP* bitmap, ALLEGRO_COLOR tint, float speed)
{
	do_fade(bitmap, tint, speed, false);
}

void fade_in_display(ALLEGRO_COLOR tint, float speed)
{
	ALLEGRO_BITMAP* clone = al_clone_bitmap(al_get_target_bitmap());

	if (clone)
	{
		do_fade(clone, tint, speed, true);
		al_destroy_bitmap(clone);
	}
}

void fade_out_display(ALLEGRO_COLOR tint, float speed)
{
	ALLEGRO_BITMAP* clone = al_clone_bitmap(al_get_target_bitmap());

	if (clone)
	{
		do_fade(clone, tint, speed, false);
		al_destroy_bitmap(clone);
	}
}

void fade_across_bitmap(ALLEGRO_BITMAP* a, ALLEGRO_BITMAP* b, ALLEGRO_COLOR tint, float speed)
{
	fade_out_bitmap(a, tint, speed * 0.5f);
	fade_in_bitmap(b, tint, speed * 0.5f);
}
