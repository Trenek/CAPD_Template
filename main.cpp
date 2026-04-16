#include <capd/capdlib.h>

int main() {
    capd::DMap pendulum(
        "time:t;"
        "var:x,y;"
        "par:w,h;"
        "fun:y-h,-x+w;"
    );

    pendulum.setParameter("w", 0);
    pendulum.setParameter("h", 0);

    uint32_t order = 10;
    capd::DOdeSolver solver{pendulum, order};

    solver.setStep(0.03);

    capd::DVector u{1.0f, 0.0f};
    double t = 0.0;

    while (true) {
        u = solver(t, u);

        printf("\r%lf %lf", u[0], u[1]);
    }

    return 0;
}
