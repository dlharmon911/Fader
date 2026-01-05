#ifndef _FADER_H_
#define _FADER_H_

static const double FADER_DEFAULT_SPEED = 1.0;
static const unsigned int FADER_SEGMENT_DIVISIONS = 50;

void fade_in_bitmap(ALLEGRO_BITMAP* bitmap, ALLEGRO_DISPLAY* display, ALLEGRO_COLOR tint, float speed);
void fade_out_bitmap(ALLEGRO_BITMAP* bitmap, ALLEGRO_DISPLAY* display, ALLEGRO_COLOR tint, float speed);
void fade_out_display(ALLEGRO_DISPLAY* display, ALLEGRO_COLOR tint, float speed);
void fade_in_display(ALLEGRO_DISPLAY* display, ALLEGRO_COLOR tint, float speed);
void fade_across_bitmap(ALLEGRO_BITMAP* a, ALLEGRO_BITMAP* b, ALLEGRO_COLOR tint, float speed);

#endif // !_FADER_H_