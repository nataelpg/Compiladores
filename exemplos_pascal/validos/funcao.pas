program funcao (input, output);
var x,y,z: integer;
var w: real;
function plus (a,b: integer) : integer;
begin
    plus := a + b
end;
begin
    read(y);
    read(x);
    z := plus(x, y) * 1.5;
    write(z)
end.
