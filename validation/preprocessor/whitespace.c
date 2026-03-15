#define S(X) #X

#if notyet
#define EXPECT(X,Y) _Static_assert(__builtin_strcmp(S(X),Y) == 0, \
				 #X " => " S(X) ", " Y "expected");
#define Y(M) EXPECT(M(,]),"[ ]")
#define N(M) EXPECT(M(,]),"[]")
#else

// We ought to add __builtin_strcmp() support to constant expressions;
// what's more, "foo"[0] should also be recognized as one...
// Sloppy length check for now...

#define __Y(X) _Static_assert(__builtin_strlen(S(X)) == 3, \
				#X " => " S(X) ", [ ] expected");
#define Y(M) __Y(M(,]))
#define __N(X) _Static_assert(__builtin_strlen(S(X)) == 2, \
				#X " => " S(X) ", [] expected");
#define N(M) __N(M(,]))
#endif

#define T1(X,R) []	// T
#define A1(X,R) [R	// A
N(T1)
N(A1)
#define T2(X,R) [ ]	// wT
#define A2(X,R) [ R	// wA
Y(T2)
Y(A2)
#define T3(X,Y) [X]	// P T
#define A3(X,Y,...) [__VA_OPT__()Y	// P A
// this one takes a bit more work to arrange - we can't just
// put two argument names without a whitespace in between.
// Fortunately, __VA_OPT__() generates a placemarker as well...

N(T3)
N(A3)

#define T4(X,Y) [X ]	// P wT
#define A4(X,Y) [X Y	// P wA
Y(T4)
Y(A4)

#define T5(X,Y) [ X]	// wP T
#define A5(X,Y,...) [ __VA_OPT__()Y	// wP A
Y(T5)
Y(A5)

#define T6(X,Y) [ X ]	// wP wT
#define A6(X,Y) [ X Y	// wP wA
Y(T6)
Y(A6)

#define T7(X,Y,...) [__VA_OPT__()__VA_OPT__()]	// P P T
#define A7(X,Y,...) [__VA_OPT__()__VA_OPT__()Y	// P P A
N(T7)
N(A7)

#define T8(X,Y,...) [__VA_OPT__() __VA_OPT__()]	// P wP T
#define A8(X,Y,...) [__VA_OPT__() __VA_OPT__()Y	// P wP A
Y(T8)
Y(A8)

#define T9(X,Y,...) [ __VA_OPT__()__VA_OPT__()]	// wP P T
#define A9(X,Y,...) [ __VA_OPT__()__VA_OPT__()Y	// wP P A
Y(T9)
Y(A9)

#define T10(X,Y,...) [ __VA_OPT__() __VA_OPT__()]	// wP wP T
#define A10(X,Y,...) [ __VA_OPT__() __VA_OPT__()Y	// wP wP A
Y(T10)
Y(A10)

#define T11(X,Y) [X ##]	// P C T
#define A11(X,Y) [X ##Y	// P C A
N(T11)
N(A11)

#define T12(X,Y) [X ## ]	// P C wT
#define A12(X,Y) [X ## Y	// P C wA
N(T12)
N(A12)

#define T13(X,Y) [ X ##]	// wP C T
#define A13(X,Y) [ X ##Y	// wP C A
Y(T13)
Y(A13)

#define T14(X,Y) [ X ## ]	// wP C wT
#define A14(X,Y) [ X ## Y	// wP C wA
Y(T14)
Y(A14)
/*
 * check-name: whitespace handling
 * check-description: verify that substitute() gets the whitespace right
 * check-command: sparse $file
 *
 * check-output-start
 * check-output-end
 */
