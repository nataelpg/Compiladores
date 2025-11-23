program funcao (input, output);

var a,b,c,d,e: integer;
var r1,r2,r3,r4,r5: real;

function plus(x,y: real): real;
begin
    x := x + x + y + 5;
    x := x + 2;
    plus := x + y
end;

begin
    read(a);
    read(b);
    read(c);
    read(d);

    r1 := plus(a * 1.2, b + 3.5);
    r1 := r1 * 2.0;
    r1 := r1 / 1.1;

    r2 := plus(c - 4.0, d * 2.3);
    r2 := r2 + r1;
    r2 := r2 * r1;
    r2 := r2 / 2.0;

    r3 := plus(r1 + r2, a * b * 0.5);
    r3 := r3 + (a + b + c + d);
    r3 := r3 * 0.75;

    r4 := plus(r3 / 2.0, plus(r1, r2));
    r4 := r4 - r3 + r1 * 0.4;
    r4 := r4 * r4;

    r5 := plus(plus(r4, r3), plus(r2, r1));
    r5 := r5 * 1.1;
    r5 := r5 / 0.9;
    r5 := r5 + (a * 2 + b * 3 + c * 4 + d * 5);

    write(r1);
    write(r2);
    write(r3);
    write(r4);
    write(r5)
end.
