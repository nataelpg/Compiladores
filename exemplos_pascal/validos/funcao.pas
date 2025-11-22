program funcao (input, output);
var x,y,z: integer;
var w: real;
function plus (a,b: integer): integer;
begin
    a := a + 2;
    plus := a + b
end;

begin
    read(x);
    read(y);
    z := plus(1 + x, y * 3) * 2;
    write(z * 1.4)
end.
