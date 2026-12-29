// Teste de biblioteca padrao: matematica, conversoes e constantes
constante inteiro BASE = 2;
constante real PI = 3.14159;

registro Medida {
    real valor;
    cadeia unidade;
}

funcao real area_circulo(real raio) {
    retorne PI * potencia(raio, BASE);
}

inicio() {
    exibir(valor_absoluto(-15));
    exibir(raiz(25.0));
    exibir(potencia(2.0, 8));
    exibir(arredondar(3.6));
    exibir(inteiro_para_cadeia(42));
    exibir(real_para_cadeia(1.5));

    Medida m;
    m.valor = area_circulo(2.0);
    m.unidade = "cm2";
    exibir(m.unidade);
    exibir(m.valor);
}
