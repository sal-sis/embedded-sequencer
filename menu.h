#ifndef MENU_H
#define MENU_H

enum Screen {
  MAIN_MENU,
  PLAY_MENU,
  SAVE_MENU,
  SAVE_SUCCESS,
  SAVE_OVERWRITE,
  //SAVE_ERROR,
  LOAD_MENU,
  LOAD_CONFIRM,
  LOAD_SUCCESS
  //DISCARD_MENU,
  //DISCARD_CONFIRM
};


void initMenu();
void updateMenu();
void drawMenu();
void requestMainMenu();
void drawMainMenu();
void drawPlayMenu();
void drawSaveMenu();
void drawSaveSuccess();
void drawSaveOverWrite();
void drawLoadConfirm();
void drawLoadSuccess();

bool isPlayMenu();



#endif
