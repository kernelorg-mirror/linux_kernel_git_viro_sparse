// gcc bug; left concat works there, right concat doesn't
// it's not just gcc -E spewing garbage - try to compile that
// with gcc -c and watch the fireworks.
#define E
#define F1 E 1 E
#define A(X,...) 1##__VA_OPT__(X)
int m1 = A(F1,...);	// left concatenation - int m1 = 11;

#define F2 sizeof m E
#define B(X,...) __VA_OPT__(X)##1
int m2 = B(F2,_);	// right concatenation - int m2 = sizeof m1;
/*
 * check-name: __VA_OPT__ interplay with ##
 * check-command: sparse -E $file
 *
 * check-output-start

int m1 = 11;
int m2 = sizeof m1;
 * check-output-end
 *
 * check-error-start
 * check-error-end
 */
