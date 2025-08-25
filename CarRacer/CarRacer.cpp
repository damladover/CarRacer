#include <allegro5/allegro.h>//temel fonk. için pencere açmak,timer vb.
#include <allegro5/allegro_primitives.h>//dikdörtgen kare çizmek için
#include <iostream>//konsola yazmak

int main() {
    if (!al_init()) {
        std::cout << "Allegro başlatılamadı!\n";
        return -1;
    }

    al_install_keyboard();//klavye girişi 
    al_init_primitives_addon();// şekil çizmek için eklenti

    const int SCREEN_W = 800;//ekran genislik
    const int SCREEN_H = 600;///yükseklik 

    ALLEGRO_DISPLAY* display = al_create_display(SCREEN_W, SCREEN_H);//pencereyi açar
    if (!display) {
        std::cout << "Ekran oluşturulamadı!\n";
        return -1;
    }

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 60);//ekranı 60 saniyede 1 yeniler
    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();//olaylar için
    al_register_event_source(queue, al_get_display_event_source(display));//bu ve asagidaki olayları kuruğa kaydede
    al_register_event_source(queue, al_get_timer_event_source(timer));
    al_register_event_source(queue, al_get_keyboard_event_source());
    al_start_timer(timer);

    bool running = true;//oyun açık mı
    bool redraw = true;// ekranı yenilemek lazım mı

    // Araba koordinatları
    float car_x = SCREEN_W / 2 - 25;
    float car_y = SCREEN_H - 100;
    float speed = 80;

    // Yol sınırları
    const int ROAD_X = 200;
    const int ROAD_WIDTH = 400;// yolun sol kenarı ve genişliği

    // Şeritler için
    float stripe_offset = 0;
    const int STRIPE_HEIGHT = 40;
    const int STRIPE_SPACING = 80;
    const float STRIPE_SPEED = 5; // Şeritlerin otomatik kayma hızı

    while (running) {
        ALLEGRO_EVENT ev;
        al_wait_for_event(queue, &ev);

        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE)
            running = false;
        else if (ev.type == ALLEGRO_EVENT_TIMER)
            redraw = true;
        else if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
            switch (ev.keyboard.keycode) {
            case ALLEGRO_KEY_ESCAPE: running = false; break;
            case ALLEGRO_KEY_LEFT: car_x -= speed; break;
            case ALLEGRO_KEY_RIGHT: car_x += speed; break;
            
            }
        }

        // Araba yol dışına çıkmasın
        if (car_x < ROAD_X) car_x = ROAD_X;
        if (car_x > ROAD_X + ROAD_WIDTH - 50) car_x = ROAD_X + ROAD_WIDTH - 50;
        

        if (redraw && al_is_event_queue_empty(queue)) {
            redraw = false;

            // Şeritleri kaydır
            stripe_offset += STRIPE_SPEED;//şeritleri kaydırmak için, eğer çizgiler üstten çıkarsa alta koy
            if (stripe_offset > STRIPE_SPACING) stripe_offset = 0;

            // Arka plan = çimen
            al_clear_to_color(al_map_rgb(0, 150, 0));

            // Yol
            al_draw_filled_rectangle(ROAD_X, 0, ROAD_X + ROAD_WIDTH, SCREEN_H, al_map_rgb(50, 50, 50));

            // Yol şeritleri
            int road_center = ROAD_X + ROAD_WIDTH / 2;
            for (int i = -STRIPE_HEIGHT; i < SCREEN_H; i += STRIPE_SPACING) {
                float y = i + stripe_offset;
                al_draw_filled_rectangle(road_center - 5, y, road_center + 5, y + STRIPE_HEIGHT, al_map_rgb(255, 255, 255));
            }

            // Araba gövdesi
            al_draw_filled_rectangle(car_x, car_y, car_x + 50, car_y + 30, al_map_rgb(0, 0, 255));//arabayı büyütebiliriz

            // Tekerlekler
            al_draw_filled_circle(car_x + 10, car_y + 35, 7, al_map_rgb(0, 0, 0));
            al_draw_filled_circle(car_x + 40, car_y + 35, 7, al_map_rgb(0, 0, 0));

            al_flip_display();
        }
    }

    // Temizlik
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);
    al_destroy_display(display);

    return 0;
}
