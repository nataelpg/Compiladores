program funcao (input, output);
var x,y,z: integer;
function plus (a,b: integer) : integer;
begin
    plus := a + b
end;
begin
    read(y);
    read(x);
    z := plus(x > y, y);
    write(z)
end.
