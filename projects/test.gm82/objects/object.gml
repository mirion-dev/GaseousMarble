#define Create_0
/*"/*'/**//* YYD ACTION
lib_id=1
action_id=603
applies_to=self
*/
gm2_hidden_init()

var name{ name = "Source Han Serif SC" }
gm2_new_font("default", name, 18)
gm2_new_font("default_bold", name, 18, gm2_font_weight_bold)
gm2_new_font("default_italic", name, 18, gm2_font_style_italic)
gm2_new_font("default_bold_italic", name, 18, gm2_font_weight_bold | gm2_font_style_italic)

gm2_set_font("default")
gm2_save_options("")

bold     = false
italic   = false
vertical = false

page  = 0
total = 5
#define KeyPress_1
/*"/*'/**//* YYD ACTION
lib_id=1
action_id=603
applies_to=self
*/
var font_changed{ font_changed = false }
if (keyboard_lastkey == ord("B")) {
    bold = !bold
    font_changed = true
} else if (keyboard_lastkey == ord("I")) {
    italic = !italic
    font_changed = true
}

if (font_changed) {
    var key{ key = "default" }
    if (bold) {
        key += "_bold"
    }
    if (italic) {
        key += "_italic"
    }

    gm2_set_font(key)
    gm2_save_options("")
}

if (keyboard_lastkey == ord("V")) {
    vertical = !vertical
}

if (keyboard_lastkey == vk_space) {
    if (!keyboard_check(vk_shift)) {
        page = (page + 1) mod total
    } else {
        page = (page - 1 + total) mod total
    }
} else if (keyboard_lastkey > ord("0") && keyboard_lastkey <= ord("0") + total) {
    page = keyboard_lastkey - ord("0") - 1
}
#define Draw_0
/*"/*'/**//* YYD ACTION
lib_id=1
action_id=603
applies_to=self
*/
gm2_draw_text(0, 0, "FPS: " + string(fps) + chr(10) + "Page: " + string(page + 1) + " / " + string(total))

var title_height{ title_height = room_height / 2 * .2 }
var table_padding{ table_padding = room_width / 2 * .05 }
var cell_padding{ cell_padding = room_width / 2 * .05 }
if (page == 0) {
    {
        gm2_set_alignment(gm2_text_alignment_center | gm2_par_alignment_center)
        gm2_draw_text(room_width / 2, title_height / 2, "gm2_set_alignment()")

        grid_mesh(
            table_padding,
            title_height,
            3,
            3,
            room_width / 2 - table_padding * 2,
            room_height / 2 - title_height,
            70,
            30,
            $e6b689
        )

        var col_header{}
        col_header[1] = "leading"
        col_header[2] = "center"
        col_header[3] = "trailing"

        var row_header{}
        row_header[1] = "near"
        row_header[2] = "center"
        row_header[3] = "far"

        var col_param{}
        col_param[1] = gm2_text_alignment_leading
        col_param[2] = gm2_text_alignment_center
        col_param[3] = gm2_text_alignment_trailing

        var row_param{}
        row_param[1] = gm2_par_alignment_near
        row_param[2] = gm2_par_alignment_center
        row_param[3] = gm2_par_alignment_far

        gm2_draw_text(grid_mesh_col[0], grid_mesh_row[0], "point")
        var i{}
        for (i = 1; i <= 3; i += 1) {
            gm2_draw_text(grid_mesh_col[i], grid_mesh_row[0], col_header[i])
            gm2_draw_text(grid_mesh_col[0], grid_mesh_row[i], row_header[i])
        }

        if (vertical) {
            gm2_set_direction(gm2_text_direction_ttb | gm2_par_direction_rtl)
        }

        var row{}
        for (row = 1; row <= 3; row += 1) {
            var col{}
            for (col = 1; col <= 3; col += 1) {
                draw_circle_color(grid_mesh_col[col], grid_mesh_row[row], 5, $e6b689, $e6b689, false)
                gm2_set_alignment(col_param[col] | row_param[row])
                gm2_draw_text(grid_mesh_col[col], grid_mesh_row[row], "Text")
            }
        }

        gm2_load_options("")
    }

    {
        gm2_set_alignment(gm2_text_alignment_center | gm2_par_alignment_center)

        grid_mesh(
            room_width / 2 + table_padding,
            title_height,
            3,
            3,
            room_width / 2 - table_padding * 2,
            room_height / 2 - title_height,
            70,
            30,
            $e6b689
        )

        gm2_draw_text(grid_mesh_col[0], grid_mesh_row[0], "box")
        var i{}
        for (i = 1; i <= 3; i += 1) {
            gm2_draw_text(grid_mesh_col[i], grid_mesh_row[0], col_header[i])
            gm2_draw_text(grid_mesh_col[0], grid_mesh_row[i], row_header[i])
        }

        if (vertical) {
            gm2_set_direction(gm2_text_direction_ttb | gm2_par_direction_rtl)
        }

        gm2_set_max_size(grid_mesh_cell_width, grid_mesh_cell_height)
        gm2_set_origin(.5, .5)
        var row{}
        for (row = 1; row <= 3; row += 1) {
            var col{}
            for (col = 1; col <= 3; col += 1) {
                gm2_set_alignment(col_param[col] | row_param[row])
                gm2_draw_text(grid_mesh_col[col], grid_mesh_row[row], "Text")
            }
        }

        gm2_load_options("")
    }

    {
        gm2_set_alignment(gm2_text_alignment_center | gm2_par_alignment_center)
        gm2_draw_text(room_width / 4, room_height / 2 + title_height / 2, "gm2_set_direction()")

        grid_mesh(
            table_padding,
            room_height / 2 + title_height,
            2,
            2,
            room_width / 2 - table_padding * 2,
            room_height / 2 - title_height - table_padding,
            70,
            30,
            $e6b689
        )

        var col_header{}
        if (!vertical) {
            col_header[1] = "ltr"
            col_header[2] = "rtl"
        } else {
            col_header[1] = "ttb"
            col_header[2] = "btt"
        }

        var row_header{}
        if (!vertical) {
            row_header[1] = "ttb"
            row_header[2] = "btt"
        } else {
            row_header[1] = "rtl"
            row_header[2] = "ltr"
        }

        var col_param{}
        if (!vertical) {
            col_param[1] = gm2_text_direction_ltr
            col_param[2] = gm2_text_direction_rtl
        } else {
            col_param[1] = gm2_text_direction_ttb
            col_param[2] = gm2_text_direction_btt
        }

        var row_param{}
        if (!vertical) {
            row_param[1] = gm2_par_direction_ttb
            row_param[2] = gm2_par_direction_btt
        } else {
            row_param[1] = gm2_par_direction_rtl
            row_param[2] = gm2_par_direction_ltr
        }

        var text{}
        text[1] = "The quick brown fox jumps over the lazy dog."
        text[2] = "يقفز الثعلب البني السريع فوق الكلب الكسول."

        var i{}
        for (i = 1; i <= 2; i += 1) {
            gm2_draw_text(grid_mesh_col[i], grid_mesh_row[0], col_header[i])
            gm2_draw_text(grid_mesh_col[0], grid_mesh_row[i], row_header[i])
        }

        gm2_set_alignment(gm2_text_alignment_leading | gm2_par_alignment_near)
        gm2_set_max_size(grid_mesh_cell_width, grid_mesh_cell_height)
        gm2_set_origin(.5, .5)
        gm2_set_line_height(.9)
        var row{}
        for (row = 1; row <= 2; row += 1) {
            var col{}
            for (col = 1; col <= 2; col += 1) {
                gm2_set_direction(col_param[col] | row_param[row])
                gm2_draw_text(grid_mesh_col[col], grid_mesh_row[row], text[col])
            }
        }

        gm2_load_options("")
    }

    {
        grid_mesh(
            room_width / 2 + table_padding,
            room_height / 2 + title_height,
            1,
            2,
            room_width / 2 - table_padding * 2,
            room_height / 2 - title_height - table_padding,
            0,
            30,
            $e6b689
        )

        var col_header{}
        col_header[1] = "leading"
        col_header[2] = "justified"

        var col_param{}
        col_param[1] = gm2_text_alignment_leading
        col_param[2] = gm2_text_alignment_justified

        gm2_set_alignment(gm2_text_alignment_center | gm2_par_alignment_center)
        var i{}
        for (i = 1; i <= 2; i += 1) {
            gm2_draw_text(grid_mesh_col[i], grid_mesh_row[0], col_header[i])
        }

        if (vertical) {
            gm2_set_direction(gm2_text_direction_ttb | gm2_par_direction_rtl)
        }

        gm2_set_alignment(gm2_text_alignment_leading | gm2_par_alignment_near)
        gm2_set_max_size(grid_mesh_cell_width, grid_mesh_cell_height)
        gm2_set_origin(.5, .5)
        var col{}
        for (col = 1; col <= 2; col += 1) {
            gm2_set_text_alignment(col_param[col])
            gm2_draw_text(grid_mesh_col[col], grid_mesh_row[1], "The quick brown fox jumps over the lazy dog.")
        }

        gm2_load_options("")
    }
} else if (page == 1) {
    {
        gm2_set_alignment(gm2_text_alignment_center | gm2_par_alignment_center)
        gm2_draw_text(room_width / 2, title_height / 2, "gm2_set_max_size()")

        var row_num{}
        var col_num{}
        var row_header{}
        var col_header{}
        if (!vertical) {
            row_num = 3
            col_num = 1
            row_header = 50
            col_header = 0
        } else {
            row_num = 1
            col_num = 3
            row_header = 0
            col_header = 30
        }

        grid_mesh(
            table_padding,
            title_height,
            row_num,
            col_num,
            room_width - table_padding * 2,
            room_height / 2 - title_height,
            row_header,
            col_header,
            $e6b689
        )

        var param{}
        if (!vertical) {
            param[1] = 600
            param[2] = 500
            param[3] = 400
        } else {
            param[1] = 200
            param[2] = 150
            param[3] = 100
        }

        var i{}
        for (i = 1; i <= 3; i += 1) {
            var xx{}
            var yy{}
            if (!vertical) {
                xx = grid_mesh_col[0]
                yy = grid_mesh_row[i]
            } else {
                xx = grid_mesh_col[i]
                yy = grid_mesh_row[0]
            }

            gm2_draw_text(xx, yy, string(param[i]))
        }

        if (vertical) {
            gm2_set_direction(gm2_text_direction_ttb | gm2_par_direction_rtl)
        }

        var i{}
        for (i = 1; i <= 3; i += 1) {
            var xx{}
            var yy{}
            if (!vertical) {
                xx = grid_mesh_col[1]
                yy = grid_mesh_row[i]
            } else {
                xx = grid_mesh_col[i]
                yy = grid_mesh_row[1]
            }

            draw_circle_color(xx, yy, 5, $e6b689, $e6b689, false)
            if (!vertical) {
                gm2_set_max_width(param[i])
            } else {
                gm2_set_max_height(param[i])
            }
            gm2_draw_text(xx, yy, "It was the best of times, 这是一个最坏的时代, それは智慧の時代であり, 어리석음의 시대이기도 했다.")
        }

        gm2_load_options("")
    }

    {
        gm2_set_alignment(gm2_text_alignment_center | gm2_par_alignment_center)
        gm2_draw_text(room_width / 4, room_height / 2 + title_height / 2, "gm2_set_word_wrapping()")

        grid_mesh(
            table_padding,
            room_height / 2 + title_height,
            1,
            4,
            room_width / 2 - table_padding * 2,
            room_height / 2 - title_height - table_padding,
            0,
            30,
            $e6b689
        )

        var col_header{}
        col_header[1] = "none"
        col_header[2] = "char"
        col_header[3] = "word"
        col_header[4] = "whole word"

        var col_param{}
        col_param[1] = gm2_word_wrapping_none
        col_param[2] = gm2_word_wrapping_char
        col_param[3] = gm2_word_wrapping_word
        col_param[4] = gm2_word_wrapping_whole_word

        var i{}
        for (i = 1; i <= 4; i += 1) {
            gm2_draw_text(grid_mesh_col[i], grid_mesh_row[0], col_header[i])
        }

        if (vertical) {
            gm2_set_direction(gm2_text_direction_ttb | gm2_par_direction_rtl)
        }

        gm2_set_alignment(gm2_text_alignment_leading | gm2_par_alignment_near)
        gm2_set_max_size(grid_mesh_cell_width, grid_mesh_cell_height)
        gm2_set_origin(.5, .5)
        gm2_set_line_height(.9)
        var col{}
        for (col = 1; col <= 4; col += 1) {
            var text{ text = "It is a truth universally acknowledged." }
            if (!vertical && col != 1) {
                text = string_repeat(chr(10), 2) + text
            }

            gm2_set_word_wrapping(col_param[col])
            gm2_draw_text(grid_mesh_col[col], grid_mesh_row[1], text)
        }

        gm2_load_options("")
    }

    {
        gm2_set_alignment(gm2_text_alignment_center | gm2_par_alignment_center)
        gm2_draw_text(room_width * 3 / 4, room_height / 2 + title_height / 2, "gm2_set_trimming()")

        grid_mesh(
            room_width / 2 + table_padding,
            room_height / 2 + title_height,
            1,
            3,
            room_width / 2 - table_padding * 2,
            room_height / 2 - title_height - table_padding,
            0,
            30,
            $e6b689
        )

        var col_header{}
        col_header[1] = "none"
        col_header[2] = "char"
        col_header[3] = "word"

        var col_param{}
        col_param[1] = gm2_trimming_none
        col_param[2] = gm2_trimming_char
        col_param[3] = gm2_trimming_word

        var i{}
        for (i = 1; i <= 3; i += 1) {
            gm2_draw_text(grid_mesh_col[i], grid_mesh_row[0], col_header[i])
        }

        if (vertical) {
            gm2_set_direction(gm2_text_direction_ttb | gm2_par_direction_rtl)
        }

        gm2_set_alignment(gm2_text_alignment_leading | gm2_par_alignment_near)
        gm2_set_max_size(grid_mesh_cell_width, grid_mesh_cell_height)
        gm2_set_origin(.5, .5)
        gm2_set_word_wrapping(gm2_word_wrapping_none)
        var col{}
        for (col = 1; col <= 3; col += 1) {
            var text{ text = "It is a truth universally acknowledged, that a single man in possession of a good fortune, must be in want of a wife." + chr(10) + "However little known the feelings or views of such a man may be on his first entering a neighbourhood, this truth is so well fixed in the minds of the surrounding families, that he is considered the rightful property of some one or other of their daughters." }
            if (!vertical && col != 1) {
                text = string_repeat(chr(10), 3) + text
            }

            gm2_set_trimming(col_param[col])
            gm2_draw_text(grid_mesh_col[col], grid_mesh_row[1], text)
        }

        gm2_load_options("")
    }
} else if (page == 2) {
    {
        gm2_set_alignment(gm2_text_alignment_center | gm2_par_alignment_center)
        gm2_draw_text(room_width / 4, title_height / 2, "gm2_set_line_spacing()")

        grid_mesh(
            table_padding,
            title_height,
            1,
            4,
            room_width / 2 - table_padding * 2,
            room_height / 2 - title_height,
            0,
            30,
            $e6b689
        )

        var col_header{}
        col_header[1] = "1x, 1x"
        col_header[2] = "0.8x, 1x"
        col_header[3] = "1.2x, 1x"
        col_header[4] = "1x, 1.5x"

        var col_param1{}
        col_param1[1] = 1
        col_param1[2] = .8
        col_param1[3] = 1.2
        col_param1[4] = 1

        var col_param2{}
        col_param2[1] = 1
        col_param2[2] = 1
        col_param2[3] = 1
        col_param2[4] = 1.5

        var i{}
        for (i = 1; i <= 4; i += 1) {
            gm2_draw_text(grid_mesh_col[i], grid_mesh_row[0], col_header[i])
        }

        if (vertical) {
            gm2_set_direction(gm2_text_direction_ttb | gm2_par_direction_rtl)
        }

        gm2_set_alignment(gm2_text_alignment_leading | gm2_par_alignment_near)
        gm2_set_max_size(grid_mesh_cell_width, grid_mesh_cell_height)
        gm2_set_origin(.5, .5)
        var col{}
        for (col = 1; col <= 4; col += 1) {
            gm2_set_line_spacing(col_param1[col], col_param2[col])
            gm2_draw_text(grid_mesh_col[col], grid_mesh_row[1], "The quick brown fox jumps over the lazy dog.")
        }

        gm2_load_options("")
    }

    {
        gm2_set_alignment(gm2_text_alignment_center | gm2_par_alignment_center)
        gm2_draw_text(room_width * 3 / 4, title_height / 2, "gm2_set_uniform_line_spacing()")

        grid_mesh(
            room_width / 2 + table_padding,
            title_height,
            1,
            4,
            room_width / 2 - table_padding * 2,
            room_height / 2 - title_height,
            0,
            30,
            $e6b689
        )

        var col_header{}
        col_header[1] = "20, 20"
        col_header[2] = "15, 20"
        col_header[3] = "30, 20"
        col_header[4] = "20, 30"

        var col_param1{}
        col_param1[1] = 20
        col_param1[2] = 15
        col_param1[3] = 30
        col_param1[4] = 20

        var col_param2{}
        col_param2[1] = 20
        col_param2[2] = 20
        col_param2[3] = 20
        col_param2[4] = 30

        var i{}
        for (i = 1; i <= 4; i += 1) {
            gm2_draw_text(grid_mesh_col[i], grid_mesh_row[0], col_header[i])
        }

        if (vertical) {
            gm2_set_direction(gm2_text_direction_ttb | gm2_par_direction_rtl)
        }

        gm2_set_alignment(gm2_text_alignment_leading | gm2_par_alignment_near)
        gm2_set_max_size(grid_mesh_cell_width, grid_mesh_cell_height)
        gm2_set_origin(.5, .5)
        var col{}
        for (col = 1; col <= 4; col += 1) {
            gm2_set_uniform_line_spacing(col_param1[col], col_param2[col])
            gm2_draw_text(grid_mesh_col[col], grid_mesh_row[1], "The quick brown fox jumps over the lazy dog.")
        }

        gm2_load_options("")
    }

    {
        gm2_set_alignment(gm2_text_alignment_center | gm2_par_alignment_center)
        gm2_draw_text(room_width / 4, room_height / 2 + title_height / 2, "gm2_set_tab_spacing()")

        var row_num{}
        var col_num{}
        var row_header{}
        var col_header{}
        if (!vertical) {
            row_num = 3
            col_num = 1
            row_header = 50
            col_header = 0
        } else {
            row_num = 1
            col_num = 3
            row_header = 0
            col_header = 30
        }

        grid_mesh(
            table_padding,
            room_height / 2 + title_height,
            row_num,
            col_num,
            room_width / 2 - table_padding * 2,
            room_height / 2 - title_height - table_padding,
            row_header,
            col_header,
            $e6b689
        )

        var param{}
        param[1] = 40
        param[2] = 80
        param[3] = 120

        var i{}
        for (i = 1; i <= 3; i += 1) {
            var xx{}
            var yy{}
            if (!vertical) {
                xx = grid_mesh_col[0]
                yy = grid_mesh_row[i]
            } else {
                xx = grid_mesh_col[i]
                yy = grid_mesh_row[0]
            }

            gm2_draw_text(xx, yy, string(param[i]))
        }

        if (vertical) {
            gm2_set_direction(gm2_text_direction_ttb | gm2_par_direction_rtl)
        }

        gm2_set_alignment(gm2_text_alignment_leading | gm2_par_alignment_near)
        gm2_set_max_size(grid_mesh_cell_width, grid_mesh_cell_height)
        gm2_set_origin(.5, .5)
        var i{}
        for (i = 1; i <= 3; i += 1) {
            var xx{}
            var yy{}
            if (!vertical) {
                xx = grid_mesh_col[1]
                yy = grid_mesh_row[i]
            } else {
                xx = grid_mesh_col[i]
                yy = grid_mesh_row[1]
            }

            gm2_set_tab_spacing(param[i])
            gm2_draw_text(xx, yy, chr(9) + "The quick brown fox jumps over the lazy dog.")
        }

        gm2_load_options("")
    }

    {
        gm2_set_alignment(gm2_text_alignment_center | gm2_par_alignment_center)
        gm2_draw_text(room_width * 3 / 4, room_height / 2 + title_height / 2, "gm2_set_letter_spacing()")

        var row_num{}
        var col_num{}
        var row_header{}
        var col_header{}
        if (!vertical) {
            row_num = 3
            col_num = 1
            row_header = 50
            col_header = 0
        } else {
            row_num = 1
            col_num = 3
            row_header = 0
            col_header = 30
        }

        grid_mesh(
            room_width / 2 + table_padding,
            room_height / 2 + title_height,
            row_num,
            col_num,
            room_width / 2 - table_padding * 2,
            room_height / 2 - title_height - table_padding,
            row_header,
            col_header,
            $e6b689
        )

        var param{}
        param[1] = 0
        param[2] = 2
        param[3] = 5

        var i{}
        for (i = 1; i <= 3; i += 1) {
            var xx{}
            var yy{}
            if (!vertical) {
                xx = grid_mesh_col[0]
                yy = grid_mesh_row[i]
            } else {
                xx = grid_mesh_col[i]
                yy = grid_mesh_row[0]
            }

            gm2_draw_text(xx, yy, string(param[i]))
        }

        if (vertical) {
            gm2_set_direction(gm2_text_direction_ttb | gm2_par_direction_rtl)
        }

        gm2_set_alignment(gm2_text_alignment_leading | gm2_par_alignment_near)
        gm2_set_max_size(grid_mesh_cell_width, grid_mesh_cell_height)
        gm2_set_origin(.5, .5)
        var i{}
        for (i = 1; i <= 3; i += 1) {
            var xx{}
            var yy{}
            if (!vertical) {
                xx = grid_mesh_col[1]
                yy = grid_mesh_row[i]
            } else {
                xx = grid_mesh_col[i]
                yy = grid_mesh_row[1]
            }

            gm2_set_letter_spacing(param[i])
            gm2_draw_text(xx, yy, "The quick brown fox jumps over the lazy dog.")
        }

        gm2_load_options("")
    }
} else if (page == 3) {
    gm2_set_alignment(gm2_text_alignment_center | gm2_par_alignment_center)
    gm2_draw_text(room_width / 2, title_height / 2, "gm2_set_transform()")

    var row_num{}
    var col_num{}
    var row_header{}
    var col_header{}
    if (!vertical) {
        row_num = 5
        col_num = 1
        row_header = 120
        col_header = 0
    } else {
        row_num = 1
        col_num = 5
        row_header = 0
        col_header = 30
    }

    grid_mesh(
        table_padding,
        title_height,
        row_num,
        col_num,
        room_width - table_padding * 2,
        room_height - title_height - table_padding,
        row_header,
        col_header,
        $e6b689
    )

    var header{}
    header[1] = "translation"
    header[2] = "scale"
    header[3] = "rotation"
    header[4] = "skew"
    header[5] = "combined"

    var i{}
    for (i = 1; i <= 5; i += 1) {
        var xx{}
        var yy{}
        if (!vertical) {
            xx = grid_mesh_col[0]
            yy = grid_mesh_row[i]
        } else {
            xx = grid_mesh_col[i]
            yy = grid_mesh_row[0]
        }

        gm2_draw_text(xx, yy, header[i])
    }

    if (vertical) {
        gm2_set_direction(gm2_text_direction_ttb | gm2_par_direction_rtl)
    }

    gm2_set_max_size(grid_mesh_cell_width, grid_mesh_cell_height)
    gm2_set_origin(.5, .5)

    var row{ row = 1 }
    var col{ col = 1 }

    gm2_set_transform()
    gm2_add_translation(sin(current_time / 500) * 20, sin(current_time / 700) * 10)
    gm2_draw_text(grid_mesh_col[col], grid_mesh_row[row], "Lorem ipsum dolor sit amet.")

    if (!vertical) {
        row += 1
    } else {
        col += 1
    }

    gm2_set_transform()
    gm2_add_scale(1 + sin(current_time / 600) * .5, 1 + sin(current_time / 750) * .5)
    gm2_draw_text(grid_mesh_col[col], grid_mesh_row[row], "Lorem ipsum dolor sit amet.")

    if (!vertical) {
        row += 1
    } else {
        col += 1
    }

    gm2_set_transform()
    gm2_add_rotation(sin(current_time / 800) * pi / 18)
    gm2_draw_text(grid_mesh_col[col], grid_mesh_row[row], "Lorem ipsum dolor sit amet.")

    if (!vertical) {
        row += 1
    } else {
        col += 1
    }

    gm2_set_transform()
    gm2_add_skew(sin(current_time / 500) * pi / 9, sin(current_time / 700) * pi / 18)
    gm2_draw_text(grid_mesh_col[col], grid_mesh_row[row], "Lorem ipsum dolor sit amet.")

    if (!vertical) {
        row += 1
    } else {
        col += 1
    }

    var phase{ phase = current_time / 400 }
    gm2_set_transform()
    gm2_add_rotation(sin(phase) * pi / 15)
    gm2_add_scale(1.15, 1.15)
    gm2_add_skew_x(cos(phase) * pi / 15)
    gm2_add_translation(cos(phase) * 60, sin(phase) * 10)
    gm2_draw_text(grid_mesh_col[col], grid_mesh_row[row], "Lorem ipsum dolor sit amet.")

    gm2_load_options("")
} else if (page == 4) {
    var row_num{}
    var col_num{}
    var row_header{}
    var col_header{}
    if (!vertical) {
        row_num = 5
        col_num = 1
        row_header = 170
        col_header = 0
    } else {
        row_num = 1
        col_num = 5
        row_header = 0
        col_header = 30
    }

    grid_mesh(
        table_padding,
        table_padding,
        row_num,
        col_num,
        room_width - table_padding * 2,
        room_height - table_padding * 2,
        row_header,
        col_header,
        $e6b689
    )

    var header{}
    header[1] = "gm2_set_color()"
    header[2] = "gm2_set_opacity()"
    header[3] = ""
    header[4] = ""
    header[5] = ""

    gm2_set_alignment(gm2_text_alignment_center | gm2_par_alignment_center)
    var i{}
    for (i = 1; i <= 5; i += 1) {
        var xx{}
        var yy{}
        if (!vertical) {
            xx = grid_mesh_col[0]
            yy = grid_mesh_row[i]
        } else {
            xx = grid_mesh_col[i]
            yy = grid_mesh_row[0]
        }

        gm2_draw_text(xx, yy, header[i])
    }

    if (vertical) {
        gm2_set_direction(gm2_text_direction_ttb | gm2_par_direction_rtl)
    }

    gm2_set_max_size(grid_mesh_cell_width, grid_mesh_cell_height)
    gm2_set_origin(.5, .5)
    gm2_save_options("item")

    var row{ row = 1 }
    var col{ col = 1 }

    var hue{ hue = current_time / 8 mod 360 }
    gm2_set_color(gm2_make_hsv(hue, 1, 1), gm2_make_hsv(hue - 90, 1, 1), gm2_make_hsv(hue - 180, 1, 1), gm2_make_hsv(hue - 270, 1, 1))
    gm2_draw_text(grid_mesh_col[col], grid_mesh_row[row], "Lorem ipsum dolor sit amet.")
    gm2_load_options("item")

    if (!vertical) {
        row += 1
    } else {
        col += 1
    }

    gm2_set_opacity((1 + sin(current_time / 700)) / 2)
    gm2_draw_text(grid_mesh_col[col], grid_mesh_row[row], "Lorem ipsum dolor sit amet.")
    gm2_load_options("item")

    gm2_load_options("")
}
