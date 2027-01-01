#ifndef SIMULATION_STRUCTS_ENUMS_H
#define SIMULATION_STRUCTS_ENUMS_H


#include <stdbool.h>
#include "SDL2/SDL.h"
#include "SDL2/SDL_image.h"
#include "SDL2/SDL_ttf.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGTH 600


typedef enum {
    TIME_TYPE_VALID,
    TIME_TYPE_INVALID,
    TIME_TYPE_LATE
} time_type;

typedef enum {
    ACTION_TYPE_RAND_FUNC,
    ACTION_TYPE_HIDE,
    ACTION_TYPE_SHOW,
    ACTION_TYPE_NEG_VISIBILITY,
} action_type;

typedef enum {
    OBJECT_TYPE_TAPPER,
    OBJECT_TYPE_SOMETHING_ELSE
} object_type;

typedef enum {
    SUB_OBJECT_TYPE_PRIMARY_TEXTURE,
    SUB_OBJECT_TYPE_SECONDARY_TEXTURE
} sub_object_type;

typedef enum {
    POOL_TYPES_BUTTON,
    POOL_TYPES_OBJECT,
    POOL_TYPES_SUB_OBJECT,
    POOL_TYPES_TEXT_UI,
    POOL_TYPES_ACTION
} pool_types;

typedef enum {
    SIZE_TYPE_SCALE,
    SIZE_TYPE_ABS_SIZE
} size_type;

typedef enum {
    BEHAVIOUR_TYPE_NONE,
    BEHAVIOUR_TYPE_ANIMATION,
    BEHAVIOUR_TYPE_FIXED_TRANSFORM
} behaviour_type;

// Extra enums
typedef enum {
    SQUARE,
    TRIANGLE,
    TEXTURE,
    CIRCLE
} object_type_enum;

typedef enum {
    IDLE,
    WALKING,
    JUMPING,
    FALLING,
    SLOW_DOWN
} all_states;

typedef enum {
    NONE = 0,
    LEFT = 1 << 0,
    RIGHT = 1 << 1,
    UP = 1 << 2,
    DOWN = 1 << 3
} direction;

typedef enum {
    COLLISION_NONE  = 0,
    COLLISION_TOP    = 1 << 0,
    COLLISION_BOTTOM = 1 << 1,
    COLLISION_LEFT   = 1 << 2,
    COLLISION_RIGHT  = 1 << 3
} collisionFlags;

typedef enum {
    LAYER_PLAYER  = 1 << 0,
    LAYER_ENEMY   = 1 << 1,
    LAYER_WALL    = 1 << 2,
    LAYER_BULLET  = 1 << 3,
} layer;

typedef enum {
    MASK_NONE    = 0,
    MASK_PLAYER  = LAYER_PLAYER,
    MASK_ENEMY   = LAYER_ENEMY,
    MASK_WALL    = LAYER_WALL,
    MASK_BULLET  = LAYER_BULLET,
} mask;

typedef enum {
    TRIGGER_ALWAYS_ACTIVE,
    TRIGGER_REPEAT_ACTIVE_TIMEFRAME,
    TRIGGER_NOT_ACTIVE,
    TRIGGER_KEY_ACTIVATE_PER_FRAME,
    TRIGGER_ACTIVATE_PER_TIME_UNIT,
    TRIGGER_KEY_ACTIVATE_WITH_COOLDOWN,
    TRIGGER_KEY_ACTIVATE_ONCE
} group_trigger;



typedef struct vec2 vec2;
typedef struct hitbox hitbox;
typedef struct string string;
typedef struct text_info_t text_info_t;
typedef struct button button;
typedef struct button_action_info button_action_info;
typedef struct group_action group_action;
typedef struct group_t group_t;
typedef struct sub_object sub_object;
typedef struct sub_object_pool sub_object_pool;
typedef struct object object;
typedef struct object_pool object_pool;
typedef struct ui_t ui_t;
typedef struct text_ui text_ui;
typedef struct text_ui_pool text_ui_pool;
typedef struct button_pool button_pool;
typedef struct action_pool action_pool;
typedef struct menu menu;
typedef struct level level;
typedef struct game_state game_state;
typedef struct game_t game_t;
typedef struct game_settings game_settings;
typedef struct game_sounds game_sounds;
typedef struct game_textures game_textures;
typedef struct game_special_effects game_special_effects;
typedef struct game_values game_values;
typedef struct game_progress game_progress;
typedef struct game_save_values game_save_values;
typedef struct game_const_values game_const_values;
typedef struct game_fonts game_fonts;
typedef struct game_IO game_IO;
typedef struct fixed_tempelate_list fixed_tempelate_list;
typedef struct values_list values_list;
typedef struct animation_data animation_data;
typedef struct texture_info texture_info;
typedef struct size_info size_info;
typedef struct vec2_float_list vec2_float_list;




struct vec2 {
    float x;
    float y;
};

struct hitbox {
    vec2 size;
    vec2 future_size;
    vec2 position;
    vec2 future_position;
    bool click_active;
};

struct size_info {
    size_type size_type;
    vec2 size;
    vec2 future_size;
};

struct vec2_float_list {
    float *x;
    float *y;
};

struct fixed_tempelate_list {
    vec2_float_list fixed_list;
    Uint64 *time_list;
    int length;
    int index;
    Uint64 time_left;
    bool active;
    bool smooth;
    vec2 initial_distance;
};

struct values_list {
    fixed_tempelate_list *pos;
    fixed_tempelate_list *size;
};


struct texture_info {
    SDL_Texture *texture;
    float original_heigth;
    float original_width;
    vec2 offset;
    bool bool_scale;
    vec2 size;
    vec2 future_size;
};

struct animation_data {
    int current_animation_index;
    float *frame_time_list;
    float *rotation_list;
    int amount_frames_animation;
    bool animation;
    int *order_animation;
};



struct string {
    char *text;
    int length;
    int capacity;
    SDL_Color color;
    TTF_Font *font;
};



struct game_const_values {
    char *languages[30];
    int amount_languages;
};

struct game_save_values {
    bool music;
    bool sound_effects;
    int music_volume;
    int sound_effects_volume;
    char language[30];
    int current_level;
    int coins;
    int diamonds;
    int level;
    int xp;
};

struct game_values {
    int coins;
    int diamonds;
    int level;
    int xp;
};

struct game_settings {
    bool music;
    bool sound_effects;
    int music_volume;
    int sound_effects_volume;
    char language[30];
};

struct game_sounds {
    // empty
};

struct game_progress {
    // empty
};

struct game_special_effects {
    // empty
};

struct game_fonts {
    TTF_Font *basic_font;
};



struct text_info_t {
    string *text;
    bool text_centered_bool;
    vec2 text_offset;
    vec2 text_size;
    bool text_pos_scaled_bool;
    bool text_size_scaled_bool;
};

struct text_ui {
    string *text;
    vec2 pos;
    vec2 size;
    bool transparant_background;
    SDL_Color background_color;
};



struct group_t {
    string *name;
    object_pool *objects;
    ui_t *ui;
};

struct group_action {
    group_t *group_id;
    action_type action;
    bool is_active;
    void (*custom_action)(group_t *group);
    group_trigger trigger;
    void *trigger_information;
    void *trigger_information2;
};

struct button_action_info {
    group_action **group_actions;
    int action_count;
    int action_capacity;
};



struct button {
    button_action_info *action_info;
    string *name;
    text_info_t text_info;
    vec2 position;
    vec2 size;
    SDL_Color color;
    SDL_Color second_color;
    sub_object_pool *details;
    bool visible;
    bool active;
    bool clicked;
    float clicked_time_left;
};



struct text_ui_pool {
    text_ui **strings;
    int *free_list;
    int count;
    int capacity;
    int free_count;
};

struct button_pool {
    button **buttons;
    int *free_list;
    int count;
    int capacity;
    int free_count;
};

struct sub_object_pool {
    sub_object **objects;
    int *free_list;
    int count;
    int capacity;
    int free_count;
};

struct object_pool {
    object **objects;
    int *free_list;
    int count;
    int capacity;
    int free_count;
};

struct action_pool {
    group_action **actions;
    int *free_list;
    int count;
    int capacity;
    int free_count;
};


struct sub_object {
    sub_object_type type;
    vec2 offset;
    bool centered_pos;
    size_info size_info;
    all_states state;
    bool visible;
    SDL_Color color;
    animation_data *animation;
    SDL_Texture *texture;
    texture_info *info_texture;
    int points;
    float texture_rotation;
    float visible_time_remaining;
    bool time_started;
    values_list *fixed_transform_lists;
};

struct object {
    object_type type;
    string *name;
    behaviour_type behaviour;
    sub_object_pool *sub_objects;
    float total_visible_time_remaining;
    hitbox transform;
    values_list *fixed_transform_lists;
    bool time_started;
    bool clicked;
    bool is_clickable;
};



struct ui_t {
    object_pool *ui_objects;
    button_pool *buttons;
    text_ui_pool *strings;
};

struct menu {
    object_pool *all_menus;
};

struct level {
    object_pool *objects;
    object_pool *sprites;
    action_pool *actions;
    ui_t *UI;
    group_t *groups;
    float time_duration;
    int points;
};



struct game_IO {
    vec2 mouse_pos;
    vec2 prev_mouse_pos;
    time_type cur_valid;
    SDL_Scancode current_key;
    time_type prev_valid;
    int previous_key;
    float key_time;
};


struct game_state {
    level *active_level;
    level **all_levels;
    menu menu;
    Uint64 dt; //ms
    Uint64 time;
};



struct game_textures {
    SDL_Texture *circle_yellow;
};




struct game_t {
    game_const_values const_values;
    game_state state;
    game_settings settings;
    game_sounds sounds;
    game_textures textures;
    game_special_effects special_effects;
    game_values values;
    SDL_Renderer *renderer;
    SDL_Window *window;
    game_progress progress;
    game_save_values save_values;
    game_fonts fonts;
    game_IO IO;
};




#endif