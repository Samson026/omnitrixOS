#include <Arduino.h>
#include <lvgl.h>
#include <LittleFS.h>

#define BUTTON_PIN 14

// LV_IMG_DECLARE(omnitrix_static);
// LV_IMG_DECLARE(ao_01)
LV_IMG_DECLARE(oa_01)
LV_IMG_DECLARE(oa_02)
LV_IMG_DECLARE(oa_03)
LV_IMG_DECLARE(oa_04)
LV_IMG_DECLARE(oa_05)
LV_IMG_DECLARE(oa_06)
LV_IMG_DECLARE(heatblast)

bool played_animation = false;
int watchopen = 0;

unsigned long lastButtonPress = 0;
unsigned long buttonPressDelay = 500;
bool buttonPressed = false;

lv_obj_t* currentAlien = NULL;

// static const lv_img_dsc_t* open_frames[] = {
//     &omnitrix_static,     // closed state (frame 0)
//     &openAnimation_01,
//     &openAnimation_02,
//     &openAnimation_03,
//     &openAnimation_04,
//     &openAnimation_05,
//     &openAnimation_06,
//     &openAnimation_07     // fully open diamond
// };
// static const lv_img_dsc_t* close_frames[] = {
//         // closed state (frame 0)
//     &openAnimation_07,
//     &openAnimation_06,
//     &openAnimation_05,
//     &openAnimation_04,
//     &openAnimation_03,
//     &openAnimation_02,
//     &openAnimation_01,
//     &omnitrix_static   // fully open diamond
// };

static const lv_img_dsc_t* open_frames[] = {
    &oa_01,
    &oa_02,
    &oa_03,
    &oa_04,
    &oa_05,
    &oa_06
};

static const lv_img_dsc_t* close_frames[] = {
    &oa_06,
    &oa_05,
    &oa_04,
    &oa_03,
    &oa_02,
    &oa_01
};

#define BUF_SIZE 240 * 50
uint8_t lv_buffer[BUF_SIZE];

static lv_obj_t* open_anim_obj = nullptr;
lv_obj_t* animimg0 = NULL; 

void buttonInterrupt();
void open_animation_event(lv_anim_t* e);

/* Tick source, tell LVGL how much time (milliseconds) has passed */
static uint32_t my_tick(void)
{
    return millis();
}


void play_open_animation() {
    // Create animimg object on the current screen
    lv_obj_center(animimg0);
    lv_animimg_set_src(animimg0, (const void **) open_frames, 6);
    lv_animimg_set_duration(animimg0, 600);
    lv_animimg_set_repeat_count(animimg0, 1);
    // lv_obj_add_event_cb(animimg0, open_animation_event, LV_EVENT_READY, NULL);
    lv_anim_t * a = lv_animimg_get_anim(animimg0);

    // Attach callback
    lv_anim_set_ready_cb(a, open_animation_event);
    lv_animimg_start(animimg0);
}

void play_close_animation() {
    // Create animimg object on the current screen
        
    lv_obj_center(animimg0);
    lv_animimg_set_src(animimg0, (const void **) close_frames, 6);
    lv_animimg_set_duration(animimg0, 600);
    lv_animimg_set_repeat_count(animimg0, 1);
    lv_animimg_start(animimg0);
}

void setup() {
    Serial.begin(9600);
    /* Initialize LVGL */
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    attachInterrupt(BUTTON_PIN, buttonInterrupt, FALLING);

    if (!LittleFS.begin(true)) {
        Serial.println("Error mounting LittleFS.");
        return;
    }
    
    // 2. Initialize LVGL PNG decoder
    #if LV_USE_PNG
        lv_png_init(); // Registers the decoder function
    #endif

    lv_init();
    /* Set the tick callback */
    lv_tick_set_cb(my_tick);
    /* Initialize the display driver */
    lv_lovyan_gfx_create(240, 240, lv_buffer, BUF_SIZE, true);

    animimg0 = lv_animimg_create(lv_screen_active());


    // lv_obj_t *label = lv_label_create(lv_screen_active());
    // lv_label_set_text(label, "Hello PlatformIO, I'm LVGL!");
    lv_obj_set_style_bg_grad_color(lv_scr_act(), lv_color_black(), 0);
    // lv_obj_align(label, LV_ALIGN_CENTER, 0, 0 );

    // lv_obj_t* img = lv_img_create(lv_scr_act());
    // lv_img_set_src(img, &omnitrix_static);
    // lv_obj_center(img);

    

    // lv_obj_t* img2 = lv_img_create(lv_scr_act());
    // lv_img_set_src(img2, &openAnimation_07);
    // lv_obj_center(img2);
    play_close_animation();

}

void loop() {
    lv_timer_handler(); // Update the UI-
    delay(5);
    if (buttonPressed) {
        // play_open_animation();
        Serial.println("in here");
        if (!watchopen) {
            play_open_animation();
            watchopen = 1;
            // if (currentAlien == NULL) {
            //     currentAlien = lv_img_create(lv_scr_act());
            // }
            // lv_img_set_src(currentAlien, &heatblast);
            // lv_obj_center(currentAlien);
        }
        else {
            play_close_animation();
            lv_obj_del(currentAlien);
            currentAlien = NULL;
            watchopen = 0;
        }
        buttonPressed = false;
        Serial.println(watchopen);
    }
}

void buttonInterrupt() {
    Serial.println("button pressed");
  if (millis() - lastButtonPress >= buttonPressDelay) {
    buttonPressed = true;
    lastButtonPress = millis();
  }
//   delay(500);
}

void open_animation_event(lv_anim_t* e) {
    Serial.println("callback called");

    if (watchopen) {
        if (currentAlien == NULL) {
            currentAlien = lv_img_create(lv_scr_act());
        }
        lv_img_set_src(currentAlien, &heatblast);
        lv_obj_center(currentAlien);
    }
}