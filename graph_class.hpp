#ifndef GRAPH_CLASS_HPP
#define GRAPH_CLASS_HPP

#include "lcd_lib.h"
#include <stdint.h>

struct Point2D {
    int32_t x, y;
};

struct RGB {
    uint8_t r, g, b;
};

class GraphElement {
public:
    RGB m_fg_color, m_bg_color;

    GraphElement( RGB t_fg_color, RGB t_bg_color ) : 
        m_fg_color( t_fg_color ), m_bg_color( t_bg_color ) {}

    void drawPixel( int32_t t_x, int32_t t_y ) { 
        lcd_put_pixel( t_x, t_y, convert_RGB888_to_RGB565( m_fg_color ) ); 
    }
    
    virtual void draw() = 0;
    virtual void hide() { swap_fg_bg_color(); draw(); swap_fg_bg_color(); }
private:
    void swap_fg_bg_color() { RGB l_tmp = m_fg_color; m_fg_color = m_bg_color; m_bg_color = l_tmp; } 
    uint16_t convert_RGB888_to_RGB565( RGB t_color ) { 
        return ((t_color.r & 0xF8) << 8) | ((t_color.g & 0xFC) << 3) | (t_color.b >> 3); 
    }
};

#endif