#include <allegro5/allegro5.h>
#include "fader.h"

typedef struct SIZE
{
	float width;
	float height;
} SIZE;

void fade_bitmap_percent(ALLEGRO_BITMAP* bitmap, ALLEGRO_COLOR tint, float percent)
{
	ALLEGRO_BITMAP* target = al_get_target_bitmap();
	SIZE bsize = { (float)al_get_bitmap_width(bitmap), (float)al_get_bitmap_height(bitmap) };
	SIZE dsize = { (float)al_get_bitmap_width(target), (float)al_get_bitmap_height(target) };
	ALLEGRO_COLOR color = { 0.0f, 0.0f, 0.0f, 0.0f };

	percent = (percent < 0.0f) ? 0.0f : percent;
	percent = (percent > 1.0f) ? 1.0f : percent;

	color.r = color.g = color.b = color.a = percent;
	al_clear_to_color(tint);
	al_draw_tinted_scaled_bitmap(bitmap, color, 0.0f, 0.0f, bsize.width, bsize.height, 0.0f, 0.0f, dsize.width, dsize.height, 0);
	al_flip_display();
}

static void do_fade(ALLEGRO_BITMAP* bitmap, ALLEGRO_COLOR tint, float seconds, bool out)
{
	float segment = ((seconds < 0.0f) ? -seconds : seconds) / (float)FADER_SEGMENT_DIVISIONS;
	float percent = 0.0f;

	for (size_t i = 0; i <= FADER_SEGMENT_DIVISIONS; ++i)
	{
		percent = (out ? (float)(FADER_SEGMENT_DIVISIONS - i) : (float)i) / (float)FADER_SEGMENT_DIVISIONS;
		fade_bitmap_percent(bitmap, tint, percent);
		al_rest(segment);
	}
}

void fade_in_bitmap(ALLEGRO_BITMAP* bitmap, ALLEGRO_COLOR tint, float seconds)
{
	do_fade(bitmap, tint, seconds, false);
}

void fade_out_bitmap(ALLEGRO_BITMAP* bitmap, ALLEGRO_COLOR tint, float seconds)
{
	do_fade(bitmap, tint, seconds, true);
}

void fade_in_display(ALLEGRO_COLOR tint, float seconds)
{
	ALLEGRO_BITMAP* clone = al_clone_bitmap(al_get_target_bitmap());

	if (clone)
	{
		do_fade(clone, tint, seconds, false);
		al_destroy_bitmap(clone);
	}
}

void fade_out_display(ALLEGRO_COLOR tint, float seconds)
{
	ALLEGRO_BITMAP* clone = al_clone_bitmap(al_get_target_bitmap());

	if (clone)
	{
		do_fade(clone, tint, seconds, true);
		al_destroy_bitmap(clone);
	}
}

void fade_across_bitmap(ALLEGRO_BITMAP* a, ALLEGRO_BITMAP* b, ALLEGRO_COLOR tint, float seconds)
{
	fade_out_bitmap(a, tint, seconds * 0.5f);
	fade_in_bitmap(b, tint, seconds * 0.5f);
}
