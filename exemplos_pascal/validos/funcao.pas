program funcao (input, output);
var x,y,z: integer;
var w: real;
function plus (a,b: integer; z: real): integer;
begin
    plus := a + b
end;

begin
    read(x);
    read(y);
    z := plus(x, y, w);
    write(z)
end.
