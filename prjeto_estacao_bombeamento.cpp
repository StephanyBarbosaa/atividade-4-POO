#include <iostream>
#include <string>

using namespace std;

class AtivoCampo {
private:
    // private: tag e bloqueado não devem ser alterados livremente por fora da classe
    string tag;
    bool bloqueado;

protected:
    // protected: area pode ser acessada e alterada pelas classes derivadas
    string area;

    void redefinirArea(string novaArea) {
        area = novaArea;
    }

public:
    AtivoCampo(string novaTag, string novaArea)
        : tag(novaTag), bloqueado(false), area(novaArea) {}

    string getTag() const {
        return tag;
    }

    bool estaBloqueado() const {
        return bloqueado;
    }

    void bloquear() {
        bloqueado = true;
    }

    void liberar() {
        bloqueado = false;
    }
};

class SensorNivel : public AtivoCampo {
private:
    // private: dados internos do sensor, protegidos contra escrita externa
    double nivelAtual;
    double limiteAlto;

public:
    // Construtor reaproveitando a base AtivoCampo
    SensorNivel(string tag, string area, double limiteAlto)
        : AtivoCampo(tag, area), nivelAtual(0.0), limiteAlto(limiteAlto) {}

    // Atualiza o nível com duas regras:
    // 1. não atualiza se o ativo estiver bloqueado
    // 2. não aceita nível negativo
    void atualizarNivel(double novoNivel) {
        if (estaBloqueado()) {
            cout << "[AVISO] " << getTag() << " esta bloqueado. Nivel nao atualizado.\n";
            return;
        }
        if (novoNivel < 0.0) {
            cout << "[AVISO] Nivel negativo ignorado para " << getTag() << ".\n";
            return;
        }
        nivelAtual = novoNivel;
    }

    void exibirResumo() const {
        cout << "[SensorNivel] Tag: " << getTag()
             << " | Area: " << area
             << " | Nivel atual: " << nivelAtual
             << " | Limite alto: " << limiteAlto << "\n";
    }

    // Declaração da friend function para inspeção técnica
    // Justificativa: o serviço de manutenção precisa acessar dados internos
    // sem abrir esses campos para o sistema inteiro
    friend void inspecaoTecnica(const SensorNivel& sensor);
};

// Definição da friend function: acessa nivelAtual e limiteAlto diretamente
void inspecaoTecnica(const SensorNivel& sensor) {
    cout << "[INSPECAO TECNICA] Tag: " << sensor.getTag()
         << " | Nivel interno: " << sensor.nivelAtual
         << " | Limite alto interno: " << sensor.limiteAlto << "\n";
}

class BombaDosadora : public AtivoCampo {
private:
    // private: vazão é dado interno, alterado apenas por método controlado
    double vazaoPercentual;

public:
    // Construtor reaproveitando a base AtivoCampo
    BombaDosadora(string tag, string area)
        : AtivoCampo(tag, area), vazaoPercentual(0.0) {}

    // Ajusta a vazão respeitando:
    // 1. bloqueio do ativo
    // 2. faixa entre 0 e 100
    void ajustarVazao(double novaVazao) {
        if (estaBloqueado()) {
            cout << "[AVISO] " << getTag() << " esta bloqueada. Vazao nao alterada.\n";
            return;
        }
        if (novaVazao < 0.0 || novaVazao > 100.0) {
            cout << "[AVISO] Vazao fora da faixa para " << getTag() << ". Ignorado.\n";
            return;
        }
        vazaoPercentual = novaVazao;
    }

    // Reaproveitando o membro protegido da base para mover o ativo de área
    void moverParaArea(string novaArea) {
        redefinirArea(novaArea);
    }

    void exibirResumo() const {
        cout << "[BombaDosadora] Tag: " << getTag()
             << " | Area: " << area
             << " | Vazao: " << vazaoPercentual << "%\n";
    }
};

int main() {
    // Criando os ativos da estação
    SensorNivel sensor("LT-501", "Reservatorio", 90.0);
    BombaDosadora bomba("PU-501", "Recalque");

    // Atualizando estados normais
    sensor.atualizarNivel(45.0);
    bomba.ajustarVazao(60.0);

    // Exibindo resumo inicial
    cout << "=== ESTADO INICIAL ===\n";
    sensor.exibirResumo();
    bomba.exibirResumo();

    // Chamando inspeção técnica do sensor (acessa dados private via friend)
    cout << "\n=== INSPECAO TECNICA ===\n";
    inspecaoTecnica(sensor);

    // Testando bloqueio
    cout << "\n=== TESTE DE BLOQUEIO ===\n";
    sensor.bloquear();
    sensor.atualizarNivel(80.0); // deve avisar que está bloqueado
    sensor.liberar();
    sensor.atualizarNivel(80.0); // agora deve funcionar

    // Movendo bomba para outra área (usa membro protected da base)
    bomba.moverParaArea("Dosagem");

    cout << "\n=== ESTADO FINAL ===\n";
    sensor.exibirResumo();
    bomba.exibirResumo();

    return 0;
}
