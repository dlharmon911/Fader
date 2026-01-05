#ifndef _FADER_H_
#define _FADER_H_

static const unsigned int FADER_SEGMENT_DIVISIONS = 50;

void fade_bitmap_percent(ALLEGRO_BITMAP* bitmap, ALLEGRO_COLOR tint, float percent);
void fade_in_bitmap(ALLEGRO_BITMAP* bitmap, ALLEGRO_COLOR tint, float seconds);
void fade_out_bitmap(ALLEGRO_BITMAP* bitmap, ALLEGRO_COLOR tint, float seconds);
void fade_out_display(ALLEGRO_COLOR tint, float seconds);
void fade_in_display(ALLEGRO_COLOR tint, float seconds);
void fade_across_bitmap(ALLEGRO_BITMAP* a, ALLEGRO_BITMAP* b, ALLEGRO_COLOR tint, float seconds);

#endif // !_FADER_H_