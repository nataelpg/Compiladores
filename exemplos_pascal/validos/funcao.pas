program funcao (input, output);
var x,y,z: integer;
function plus (a,b: integer): integer;
begin
    plus := a + b
end;
begin

    read(x);
    read(y);
    z := plus( 5 , 4);
    write(z)
end.
