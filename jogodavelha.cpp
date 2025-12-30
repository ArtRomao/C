#include <iostream>
#include <cstdlib>

void criarMesa(char mesa[3][3]);
void imprimirMesaFinal(char mesa[3][3], char vencedor);
void imprimirMesaLinha(char mesa[3][3]);
void imprimirMesaColuna(char mesa[3][3]);
int inserirMesa(char mesa[3][3], int linha, int coluna, char padrao);
void adversario(char mesa[3][3]);
char verificarMesa(char mesa[3][3]);
int contarMesa(char mesa[3][3]);
void jogador(char mesa[3][3], char padrao);

int main(){
    setlocale(LC_ALL, "pt_BR.UTF-8");
    char vencedor = '-', mesa[3][3];
    int op;
    
    criarMesa(mesa);

    do{
        std::cout << "====================================================\n";
        std::cout << "Escolha como o jogo será jogado:\n";
        std::cout << "1 - Jogador vs. Jogador\n";
        std::cout << "2 - Jogador vs. Máquina\n";
        std::cout << "====================================================\n";
        std::cin >> op;
        if(op!=1 && op!=2){
            std::cout << "Opção inválida.\n";
        }
    }while((op!=1) && (op!=2));

    if(op==1){
        while(vencedor == '-'){

            jogador(mesa,'X');

            vencedor = verificarMesa(mesa);
            if(vencedor != '-'){
                imprimirMesaFinal(mesa, vencedor);
                break;
            }

            jogador(mesa,'O');

            vencedor = verificarMesa(mesa);
            if(vencedor != '-'){
                imprimirMesaFinal(mesa, vencedor);
                break;
            }
        }
    }else if(op==2){
        while(vencedor == '-'){

            jogador(mesa,'X');

            vencedor = verificarMesa(mesa);
            if(vencedor != '-'){
                imprimirMesaFinal(mesa, vencedor);
                break;
            }

            adversario(mesa);

            vencedor = verificarMesa(mesa);
            if(vencedor != '-'){
                imprimirMesaFinal(mesa, vencedor);
                break;
            }
        }
    }
    

    return 0;
}

void jogador(char mesa[3][3], char padrao){
    int coluna, linha, sucesso = 1;
    while(true){
        std::cout << "=================== VOCE É O " << '"' << padrao << '"' << " ===================\n";
            imprimirMesaLinha(mesa);
            std::cout << "Escolha qual linha deve ser inserida (1-3): ";
            std::cin >> linha;
        
        if(linha != 1){
            if(linha != 2){
                if(linha != 3){
                    std::cout << "====================================================\n";
                    std::cout << "Opcao inválida.\n";
                    continue;
                }
            }
        }

        do{
            std::cout << "=================== VOCE É O " << '"' << padrao << '"' << " ===================\n";
            imprimirMesaColuna(mesa);
            std::cout << "Escolha qual coluna deve ser inserida (1-3): ";
            std::cin >> coluna;

            if(coluna != 1){
                if(coluna != 2){
                    if(coluna != 3){
                        std::cout << "====================================================\n";
                        std::cout << "Opcao inválida.\n";
                        continue;
                    }
                }
            }
        }while((coluna != 1) && (coluna != 2) && (coluna != 3));
        sucesso = inserirMesa(mesa, linha, coluna, padrao);
        if(sucesso == 1){
            std::cout << "====================================================\n";
            std::cout << "O espaço já está ocupado.\n";
            continue;
        }
        if(sucesso == 0) return;
    }
}

int contarMesa(char mesa[3][3]){
    int cont = 0;
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(mesa[i][j] != '-'){
                cont++;
            }
        }
    }
    return cont;
}

char verificarMesa(char mesa[3][3]){
    if(mesa[0][0] != '-'){
        if(mesa[0][1] == mesa[0][0]){
            if(mesa[0][2] == mesa[0][0]){
                return mesa[0][0];
            }
        }
        if(mesa[1][0] == mesa[0][0]){
            if(mesa[2][0] == mesa[0][0]){
                return mesa[0][0];
            }
        }
        if(mesa[1][1] == mesa[0][0]){
            if(mesa[2][2] == mesa[0][0]){
                return mesa[0][0];
            }
        }
    }
    if(mesa[0][2] != '-'){
        if(mesa[1][1] == mesa[0][2]){
            if(mesa[2][0] == mesa[0][2]){
                return mesa[0][2];
            }
        }
        if(mesa[1][2] == mesa[0][2]){
            if(mesa[2][2] == mesa[0][2]){
                return mesa[0][2];
            }
        }
    }
    if(mesa[2][0] != '-'){
        if(mesa[2][1] == mesa[2][0]){
            if(mesa[2][2] == mesa[2][0]){
                return mesa[2][0];
            }
        }
    }
    if(mesa[1][0] != '-'){
        if(mesa[1][1] == mesa[1][0]){
            if(mesa[1][2] == mesa[1][0]){
                return mesa[1][0];
            }
        }
    }
    if(mesa[0][1] != '-'){
        if(mesa[1][1] == mesa[0][1]){
            if(mesa[2][1] == mesa[0][1]){
                return mesa[0][1];
            }
        }
    }
    if(contarMesa(mesa) == 9){
        std::cout << "====================================================\n";
        std::cout << "Deu velha!\n";
        criarMesa(mesa);
    }
    return '-';
}

void adversario(char mesa[3][3]){
    int sucesso = 1;
    while(sucesso == 1){
        int x = (rand() % 3) + 1;
        int y = (rand() % 3) + 1;
        sucesso = inserirMesa(mesa, x, y, 'O');
    }
}

int inserirMesa(char mesa[3][3], int linha, int coluna, char padrao){
    if(mesa[linha-1][coluna-1] == '-'){
        mesa[linha-1][coluna-1] = padrao;
        return 0;
    }
    return 1;
}

void imprimirMesaLinha(char mesa[3][3]){
    std::cout << "1 " << mesa[0][0] << ' ' << mesa[0][1] << ' ' << mesa[0][2] << '\n';
    std::cout << "2 " << mesa[1][0] << ' ' << mesa[1][1] << ' ' << mesa[1][2] << '\n';
    std::cout << "3 " << mesa[2][0] << ' ' << mesa[2][1] << ' ' << mesa[2][2] << '\n';
}

void imprimirMesaColuna(char mesa[3][3]){
    std::cout << " 1 2 3\n";
    std::cout << " " << mesa[0][0] << ' ' << mesa[0][1] << ' ' << mesa[0][2] << '\n';
    std::cout << " " << mesa[1][0] << ' ' << mesa[1][1] << ' ' << mesa[1][2] << '\n';
    std::cout << " " << mesa[2][0] << ' ' << mesa[2][1] << ' ' << mesa[2][2] << '\n';
}

void imprimirMesaFinal(char mesa[3][3], char vencedor){
    std::cout << "====================================================\n";
    std::cout << "  1 2 3\n";
    std::cout << "1 " << mesa[0][0] << ' ' << mesa[0][1] << ' ' << mesa[0][2] << '\n';
    std::cout << "2 " << mesa[1][0] << ' ' << mesa[1][1] << ' ' << mesa[1][2] << "   O VENCEDOR É O " << '"' << vencedor << '"' << "!\n";
    std::cout << "3 " << mesa[2][0] << ' ' << mesa[2][1] << ' ' << mesa[2][2] << '\n';
    std::cout << "====================================================\n";
}

void criarMesa(char mesa[3][3]){
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            mesa[i][j] = '-';
        }
    }
}