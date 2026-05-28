#pragma once

#include "stdint.h"


typedef struct 
{
    uint8_t max_displayed_rows;  // Количество отображаемых строк на экране
    uint8_t items_qnt;           // Количество пунктов списка (для отображния)

    uint8_t row;                 // Выбранная строка (на которой сейчас указатель)

    uint8_t first_item;          // Пункт списка, который в данный момент первым отображается на экране
    uint8_t item;                // Выбранный пункт списка
    
    void (*draw_item)(uint8_t row, uint8_t item);                       // Callback-функция для отображения пункта списка на нужной строке дисплея
    void (*draw_arrow)(uint8_t row_prv_pos, uint8_t row_curr_pos);      // Callback-функция для смещения укуазателя на другую строку дисплея
}MenuScrollListT;


void scroll_menu_init(MenuScrollListT *scroll_menu, uint8_t max_displayed_rows, uint8_t items_qnt, uint8_t row, uint8_t item, void (*draw_item)(uint8_t row, uint8_t item),  void (*draw_arrow)(uint8_t row_prv_pos, uint8_t row_curr_pos));
void scroll_menu_show(MenuScrollListT *scroll_menu);
void scroll_menu_next_item(MenuScrollListT *scroll_menu);
void scroll_menu_prv_item(MenuScrollListT *scroll_menu);

uint8_t scroll_menu_get_row(MenuScrollListT *scroll_menu);
uint8_t scroll_menu_get_item(MenuScrollListT *scroll_menu);