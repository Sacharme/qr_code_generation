#include "Utilitaires.h"
#include "Initialisations.h"
#include "Data.h"

int main() {
    bool running = true, redraw = false;
    Code code = initialiser_code();
    Allegro allegro = initialiser_allegro_components();

    data_input(&code);

    while (running) {
        ALLEGRO_EVENT ev;
        al_wait_for_event(allegro.event_queue, &ev);

        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
        } else if (ev.type == ALLEGRO_EVENT_TIMER) {
            redraw = true;
        }

        if (redraw && al_is_event_queue_empty(allegro.event_queue)) {
            affichage_code(code);
            redraw = false;
        }
    }

    al_destroy_display(allegro.display);
    al_destroy_event_queue(allegro.event_queue);
    al_destroy_timer(allegro.timer);
}