#include "scroll_menu.h"



void scroll_menu_init(MenuScrollListT *scroll_menu, uint8_t max_displayed_rows, uint8_t items_qnt, uint8_t row, uint8_t item, void (*draw_item)(uint8_t row, uint8_t item),  void (*draw_arrow)(uint8_t row_prv_pos, uint8_t row_curr_pos))
{
    scroll_menu->max_displayed_rows = (max_displayed_rows < items_qnt) ? max_displayed_rows : items_qnt;
    scroll_menu->items_qnt = items_qnt;
    scroll_menu->item = item;

    scroll_menu->first_item = item-row;
    scroll_menu->row = row;

    scroll_menu->draw_item = draw_item;
    scroll_menu->draw_arrow = draw_arrow;
}



void scroll_menu_show(MenuScrollListT *scroll_menu)
{
    for(uint8_t row = 0; row < scroll_menu->max_displayed_rows; row++)
        scroll_menu->draw_item(row, scroll_menu->first_item+row);

    scroll_menu->draw_arrow(scroll_menu->row, scroll_menu->row);
}



void scroll_menu_next_item(MenuScrollListT *scroll_menu)
{
    if(scroll_menu->row < (scroll_menu->max_displayed_rows - 1))
    {
        scroll_menu->row++;
        scroll_menu->item++;
        scroll_menu->draw_arrow(scroll_menu->row-1, scroll_menu->row);
    }
    else
    {
        if(scroll_menu->item < (scroll_menu->items_qnt - 1))
        {
            scroll_menu->first_item++;
            scroll_menu->item++;
            scroll_menu_show(scroll_menu);
        }
    }
}


void scroll_menu_prv_item(MenuScrollListT *scroll_menu)
{
    if(scroll_menu->row)
    {
        scroll_menu->row--;
        scroll_menu->item--;
        scroll_menu->draw_arrow(scroll_menu->row+1, scroll_menu->row);
    }
    else
    {
        if(scroll_menu->item)
        {
            scroll_menu->first_item--;
            scroll_menu->item--;
            scroll_menu_show(scroll_menu);
        }
    }
}


uint8_t scroll_menu_get_row(MenuScrollListT *scroll_menu)
{
    return scroll_menu->row;

}


uint8_t scroll_menu_get_item(MenuScrollListT *scroll_menu)
{
    return scroll_menu->item;
}