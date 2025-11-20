#include <iostream>
#include <queue>
#include <string>

using namespace std;

struct Paciente {
    string senha;
    char prioridade;  
    int chegada;
};

int minutos(int h, int m) {
    return h * 60 + m;
}

void hora(int h, int m) {
    if (h < 10) cout << "0";
    cout << h << " ";

    if (m < 10) cout << "0";
    cout << m << " ";
}

int main() {

    queue<Paciente> fV, fA, fD, fB;

    int atendidos = 0;
    int qV = 0, qA = 0, qD = 0, qB = 0;

    int pico = 0;
    int maiorEspera = 0;

    char acao;

    while (cin >> acao) {

        if (acao == 'C') {

            Paciente p;
            int hh, mm;

            cin >> p.senha >> p.prioridade >> hh >> mm;
            p.chegada = minutos(hh, mm);

            switch (p.prioridade) {
                case 'V': fV.push(p); break;
                case 'A': fA.push(p); break;
                case 'D': fD.push(p); break;
                default:  fB.push(p); break;
            }

            int total = fV.size() + fA.size() + fD.size() + fB.size();
            if (total > pico) pico = total;
        }

        else if (acao == 'A') {

            int hh, mm;
            cin >> hh >> mm;

            int agora = minutos(hh, mm);

            hora(hh, mm);

            if (fV.empty() && fA.empty() && fD.empty() && fB.empty()) {
                cout << "Sem pacientes aguardando atendimento\n";
                continue;
            }

            Paciente p;

            if (!fV.empty()) {
                p = fV.front();
                fV.pop();
                qV++;
            }
            else {
                if (!fA.empty()) {
                    p = fA.front();
                    fA.pop();
                    qA++;
                }
                else {
                    if (!fD.empty()) {
                        p = fD.front();
                        fD.pop();
                        qD++;
                    }
                    else {
                        p = fB.front();
                        fB.pop();
                        qB++;
                    }
                }
            }

            int espera = agora - p.chegada;
            if (espera > maiorEspera) maiorEspera = espera;

            atendidos++;
        }

        else if (acao == 'D') {
            cout << "V:" << fV.size()
                 << " A:" << fA.size()
                 << " D:" << fD.size()
                 << " B:" << fB.size()
                 << " | Atendidos:" << atendidos << "\n";
        }

        else if (acao == 'Q') {

            cout << "--- RELATORIO FINAL ---\n";
            cout << "Total atendidos: " << atendidos << "\n";

            cout << "Por prioridade: "
                 << "V=" << qV << " "
                 << "A=" << qA << " "
                 << "D=" << qD << " "
                 << "B=" << qB << "\n";

            cout << "Pico de lotacao: " << pico << "\n";
            cout << "Espera maxima: " << maiorEspera << " min\n";

            break;
        }
    }

    return 0;
}