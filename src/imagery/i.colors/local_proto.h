/* bars.c */
int allocate_color_bars(void);
int fill_color_bar(char channel);
int display_color_bar(View *view);
/* colors.c */
int display_color_assignment(void);
int load_colors(void);
int change_color_assignment(int x, int y);
/* driver.c */
int driver(void);
/* graphics.c */
int Init_graphics(void);
int Solid_box(int top, int bottom, int left, int right);
int Outline_box(int top, int bottom, int left, int right);
int Text_width(const char *text);
int Text(const char *text, int top, int bottom, int left, int right, int border, int centered);
int Uparrow(int top, int bottom, int left, int right);
int Downarrow(int top, int bottom, int left, int right);
int Erase_view(View *view);
/* image.c */
int draw_image(View *view, int channel);
int draw_red_band(void);
int draw_grn_band(void);
int draw_blu_band(void);
/* info.c */
int display_red_color_info(void);
int display_grn_color_info(void);
int display_blu_color_info(void);
/* input.c */
int Input_pointer(Objects *objects);
int Input_box(Objects *objects, int x, int y);
int Input_keyboard(int (*keyboard)(void));
int Menu_msg(const char *message);
int Start_mouse_in_menu(void);
/* main.c */
int Beep(void);
/* mouse.c */
int Mouse_pointer(int *x, int *y, int *button);
int Mouse_box_anchored(int anchor_x, int anchor_y, int *x, int *y, int *button);
int Get_mouse_xy(int *x, int *y);
int Set_mouse_xy(int x, int y);
/* title.c */
int display_title(void);
