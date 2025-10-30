program nested (input, output);
var x: integer;

function f(a: integer): integer;
    function g(b: integer): integer;
    begin
        g := b + 1
    end;
begin
    f := g(a)
end;

begin
    x := f(10);
    write(x)
end.