struct Operandos {
    double a;
    double b;
};

program CALC_PROG {
    version CALC_VERS {
        double SUMA(Operandos) = 1;
        double RESTA(Operandos) = 2;
        double MULTIPLICACION(Operandos) = 3;
        double DIVISION(Operandos) = 4;
    } = 1;
} = 0x41111111;


