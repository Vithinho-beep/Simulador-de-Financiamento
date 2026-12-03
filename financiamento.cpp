#include <cmath>
#include <emscripten/emscripten.h>

extern "C" {

// Valor de cada parcela (Tabela Price). juros_mensal em %, ex.: 1.5
EMSCRIPTEN_KEEPALIVE
double valor_parcela(double valor_bem, double valor_entrada,
                     double juros_mensal, int parcelas) {
    double financiado = valor_bem - valor_entrada;
    if (parcelas <= 0 || financiado <= 0) return NAN;

    double i = juros_mensal / 100.0;
    if (i == 0) return financiado / parcelas;

    return financiado * i / (1 - std::pow(1 + i, -parcelas));
}

// Total pago ao final de todas as parcelas
EMSCRIPTEN_KEEPALIVE
double total_pago(double valor_bem, double valor_entrada,
                  double juros_mensal, int parcelas) {
    return valor_parcela(valor_bem, valor_entrada, juros_mensal, parcelas) * parcelas;
}

}