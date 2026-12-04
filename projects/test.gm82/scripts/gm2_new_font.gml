var arg3{ arg3 = 0 }
var arg4{ arg4 = "" }
if (argument_count >= 4) {
    arg3 = argument[3]

    if (argument_count >= 5) {
        arg4 = argument[4]
    }
}

return external_call(global.fn_gm2_hidden_new_font,
    external_call(global.fn_gm2_hidden_to_real, argument0),
    external_call(global.fn_gm2_hidden_to_real, argument1),
    argument2,
    arg3,
    external_call(global.fn_gm2_hidden_to_real, arg4)
)
