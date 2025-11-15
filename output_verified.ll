@x = global i32 0
@y = global i32 0
@z = global i32 0

define i32 @plus (i32 %a, i32 %b) {
entry:
    %tmp0 = add i32 %a, %b
    ret i32 %tmp0
}
