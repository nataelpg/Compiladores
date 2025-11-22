@x = global i32 0
@y = global i32 0
@z = global i32 0

@w = global double 0.0

define i32 @plus (i32 %a, i32 %b) {
entry:
    %tmp2 = add i32 %a, %b

    ret i32 %tmp2
}
define i32 @main() {
entry:
store double 1.4, double* @x
%tmp4 = load double, double* @x
%tmp6 = load i32, i32* @y
