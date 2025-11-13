#include <iostream>
#include <string>

using namespace std;

#define N 1000

int posU = 0;
int posL = 0;


struct Usuario{
    int matricula;
    string nome;
    int tipo;
};

struct Livro{
    int codigo;
    string titulo;
    string autor;
    string edicao;
    Usuario user;
};

void menu(){
    cout << "------------ MENU DE OPCOES ------------\n";
    cout << "1 - para cadastrar um Usuario.\n";
    cout << "2 - para cadastrar um Livro.\n";
    cout << "3 - para listar usuarios cadastradas.\n";
    cout << "4 - para listar livros cadastradas.\n";
    cout << "5 - Buscar livros por usuario.\n";
    cout << "6 - Relatorio geral.\n";
    cout << "0 - para sair.\n";
    cout << "Digite sua opcao: ";

};

void mostrar(Usuario vet[]){
    cout << "--------------------------------------\n";
    for(int i=0; i<posU; i++){
        if(vet[i].matricula > 0){
            cout <<"Informacoes do usuario. ID: " << i+1 << endl;
            cout <<"matricula: " << vet[i].matricula << endl;
            cout <<"nome: " << vet[i].nome << endl;
            if(vet[i].tipo == 1)
                cout <<"Usuario e do tipo: Aluno" << endl;
            else if(vet[i].tipo == 2)
                cout <<"Usuario e do tipo: Professor" << endl;

        }
    }
}

void mostrarL(Livro vet[]){
    int op;
    cout << "--------------------------------------\n";
    for(int i=0; i<posL; i++){
        if(vet[i].codigo > 0){
            cout <<"Informacoes do Livro. ID: " << i+1 << endl;
            cout <<"Codigo do livro: " << vet[i].codigo << endl;
            cout <<"Titulo: " << vet[i].titulo << endl;
            cout <<"Autor: " << vet[i].autor << endl;
            cout <<"Edicao: " << vet[i].edicao << endl;
            if(vet[i].user.matricula == 0){
                cout <<"O livro esta vinculado a nenhum usuario" << endl;

            }
            else{
                cout <<"Esta vinculado a o usuario com a matricula: " << vet[i].user.matricula<< endl;
            }
        }
    }

}



void cadastrar(Usuario *u, Usuario vet[]){
    int m;
    cout << "--------------------------------------\n";
    cout <<"Digite o numero de matricula: ";
    cin.ignore();
    cin >> m;
    for(int i=0; i<posU; i++){
        if(vet[i].matricula == m){
            cout <<"Usuario ja cadastrado, inserir outro valor" << endl;
            cout <<"Digite o numero de matricula: ";
            cin.ignore();
            cin >> m;
        }
    };

    u->matricula = m;
    cout <<"Digite o nome: ";
    cin.ignore();
    cin >> u->nome;
    cout <<"Se voce e aluno digite o valor 1, se voce e professor digite 2: ";
    cin.ignore();
    cin >> u->tipo;

}


void cadastrarL(Livro *l, Usuario vet[]){
    int op;
    int m;
    cout << "--------------------------------------\n";
    cout <<"Digite o codigo do livro: ";
    cin.ignore();
    cin >> l->codigo;
    cout <<"Digite o titulo do livro: ";
    cin.ignore();
    cin >> l->titulo;
    cout <<"Digite o nome do autor do livro: ";
    cin.ignore();
    cin >> l->autor;
    cout <<"Digite edicao do livro: ";
    cin.ignore();
    cin >> l->edicao;
    cout <<"Deseja vincular o livro a algum usuario se sim digite 1 se nao digite 0: ";
    cin.ignore();
    cin >> op;

    if(op == 0){
        cin.ignore();
        l->user.matricula = 0;
    }
    else if(op == 1){
        cout << "Digite a matricula do usuario: ";
        cin.ignore();
        cin >> m;

        for(int i=0; i<posU; i++){
            if(vet[i].matricula == m){
                cout <<"Vinculado com sucesso" << endl;
                l->user.matricula = m;
            }
            else{
                cout << "Digite uma matricula existente: ";
                cin.ignore();
                cin >> m;
            }
        }
    }


}


void Busca(Livro vet[]){
    int m;
    cout << "Digite a matricula do usuario: ";
    cin.ignore();
    cin >> m;
    for(int i=0; i<posL; i++){
        if(m == vet[i].user.matricula){
            cout <<"Matricula do usuario que esta com o livro: " << vet[i].user.matricula << endl;
            cout <<"Codigo do livro: " << vet[i].codigo << endl;
            cout <<"Titulo: " << vet[i].titulo << endl;
            cout <<"Autor: " << vet[i].autor << endl;
            cout <<"Edicao: " << vet[i].edicao << endl;
        }
        else{
            cout << "Digite uma matricula que exista: ";
            cin >> m;
        }
    }

}

void Relatorio(Livro vet[]){
    int cont;
    cout << "--------------------------------------\n";
    for(int i=0; i<posL; i++){
        if(vet[i].user.matricula > 0){
            cont++;
        }

    }
    for(int i=1; i<posL; i++){
        cout <<"O usuario: " << vet[i].user.matricula << endl;
        cout << "Numero totais de livros emprestados: " << cont << endl;
    }

}

void adUsuario(Usuario vet[], Usuario u){
    vet[posU++] = u;
}



void adLivro(Livro vet[], Livro l){
    vet[posL++] = l;
}


using namespace std;


int main(){


    Usuario esteUsuario;
    Usuario vetorUsuario[1000];

    Livro esteLivro;
    Livro vetorLivro[1000];

    int opcao;

    menu();
    cin >> opcao;
    while (opcao != 0){
        switch(opcao) {
            case 1:
                cadastrar(&esteUsuario, vetorUsuario);
                adUsuario(vetorUsuario, esteUsuario);
                break;
            case 2:
                cadastrarL(&esteLivro, vetorUsuario);
                adLivro(vetorLivro, esteLivro);
                break;
            case 3:
                mostrar(vetorUsuario);
                break;
            case 4:
                mostrarL(vetorLivro);
                break;

            case 5:
                Busca(vetorLivro);
                break;

            case 6:
                Relatorio(vetorLivro);
                break;

            default:
                cout << "Opcao invalida. Digite novamente...\n";
                break;
        }
        menu();
        cin >> opcao;
    }


    return 0;

}
