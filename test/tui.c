#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define OTL_TUI_IMPLEMENTATION
#include "otl_tui.h"

#include "common.h"


static void on_g(OTL_TUI_HDL* hdl, void* args) {
  (void)hdl;
  OTL_TUI_WIDGET w = (OTL_TUI_WIDGET)args;
  otl_widget_show(w, false);
}

static void on_f(OTL_TUI_HDL* hdl, void* args) {
  (void)hdl;
  OTL_TUI_WIDGET w = (OTL_TUI_WIDGET)args;
  otl_widget_show(w, true);
}

static void on_quit(OTL_TUI_HDL* hdl, void* args) {
  (void)hdl;
  *(bool*)args = false;
}

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;

  init_io();

  OTL_TUI_HDL tui = {0};

  if (!otl_tui_create(&tui, malloc, free, tx_buffer, rx_buffer)) goto err_1;

  OTL_TUI_WIDGET upper_line = otl_widget_create(&tui, OTL_TUI_WIDGET_LINE);
  if (!upper_line) goto err_2;

  OTL_TUI_WIDGET bottom_line = otl_widget_create(&tui, OTL_TUI_WIDGET_LINE);
  if (!upper_line) goto err_2;

  OTL_TUI_WIDGET background = otl_widget_create(&tui, OTL_TUI_WIDGET_BACKGROUND);
  otl_widget_color_background(background, OTL_TUI_COLOR_BLUE);

  OTL_TUI_WIDGET ctj = otl_widget_create(&tui, OTL_TUI_WIDGET_TEXT);
  OTL_TUI_WIDGET ctj_val = otl_widget_create(&tui, OTL_TUI_WIDGET_FLOAT);


  OTL_TUI_WIDGET group1 = otl_widget_create(&tui, OTL_TUI_WIDGET_GROUP);
  OTL_TUI_WIDGET group2 = otl_widget_create(&tui, OTL_TUI_WIDGET_GROUP);
  

  otl_widget_pos(background, (OTL_TUI_POS){.x=0, .y=0}, (OTL_TUI_POS){.x=80, .y=25});

  otl_widget_ctl(upper_line, '=');
  otl_widget_pos(upper_line, (OTL_TUI_POS){.x=0, .y=0}, (OTL_TUI_POS){.x=80, .y=0});
  otl_widget_color_background(upper_line, OTL_TUI_COLOR_WHITE);
  otl_widget_color_foreground(upper_line, OTL_TUI_COLOR_BLACK);


  otl_widget_ctl(bottom_line, '=');
  otl_widget_pos(bottom_line, (OTL_TUI_POS){.x=0, .y=25}, (OTL_TUI_POS){.x=80, .y=25});
  otl_widget_color_background(bottom_line, OTL_TUI_COLOR_WHITE);
  otl_widget_color_foreground(bottom_line, OTL_TUI_COLOR_BLACK);


  otl_widget_pos(ctj, (OTL_TUI_POS){.x=2, .y=3}, (OTL_TUI_POS){.x=10, .y=3});
  otl_widget_ctl(ctj, "CTJ:");
  otl_widget_color_foreground(ctj, OTL_TUI_COLOR_BRIGHT_WHITE);


  otl_widget_pos(ctj_val, (OTL_TUI_POS){.x=10, .y=3}, (OTL_TUI_POS){.x=20, .y=3});
  otl_widget_color_foreground(ctj_val, OTL_TUI_COLOR_BRIGHT_WHITE);

  otl_widget_ctl(group2, ctj, ctj_val);


  float value = 0.0f;
  bool running = true;

  if (!otl_input_create(&tui, 'g', on_g, group2)) goto err_2;
  if (!otl_input_create(&tui, 'f', on_f, group2)) goto err_2;
  if (!otl_input_create(&tui, 'q', on_quit, &running)) goto err_2;

  while(running) {
    otl_widget_ctl(ctj_val, value);
    value += 0.1;
    otl_update(&tui);
    sleep(1);
  }
  

  

  otl_tui_free(&tui);
  return 0;

err_2:
  otl_tui_free(&tui);
err_1:
  printf("OTL_TUI_CREATE ERROR! \n");
  return 1;
}
