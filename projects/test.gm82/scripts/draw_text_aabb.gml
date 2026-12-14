var xx{ xx = argument0 }
var yy{ yy = argument1 }
var text{ text = argument2 }
var color{ color = argument3 }

gm2_draw_text(xx, yy, text)
if (color > 0) {
    draw_rectangle_color(
        xx + gm2_get_aabb_x(text),
        yy + gm2_get_aabb_y(text),
        xx + gm2_get_aabb_x(text) + gm2_get_aabb_width(text),
        yy + gm2_get_aabb_y(text) + gm2_get_aabb_height(text),
        color,
        color,
        color,
        color,
        true
    )
}
