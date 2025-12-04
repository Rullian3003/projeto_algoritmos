/*

Rullian Andriel Pianca
TADS2

*/
#include <iostream>
#include <string>
#include <fstream>
#include <cstring>

using namespace std;

#define N 1000

int posU = 0;
int posL = 0;
int posG = 0;


struct Usuario{
    int matricula;
    char nome[100];
    int tipo;
};



struct Livro{
    int codigo;
    char titulo[100];
    char autor[100];
    char edicao[100];
    Usuario user;
};

struct Genero{
    char nome[100];
};


void menu(){
    cout << "------------ MENU DE OPCOES ------------\n";
    cout << "1 - para cadastrar um Usuario.\n";
    cout << "2 - para cadastrar um Livro.\n";
    cout << "3 - para cadastrar um Genero.\n";
    cout << "4 - para listar usuarios cadastrados.\n";
    cout << "5 - para listar livros cadastradas.\n";
    cout << "6 - para listar genero cadastrados.\n";
    cout << "7 - Buscar livros por usuario.\n";
    cout << "8 - Relatorio geral.\n";
    cout << "9 - Salvar Informacoes.\n";
    cout << "10 - Carregar Informacoes.\n";
    cout << "0 - para sair.\n";
    cout << "Digite sua opcao: ";

};

void mostrar(Usuario vet[], int posU){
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
void mostrarA(Genero vet[]){
    cout << "--------------------------------------\n";
    for(int i=0; i<posG; i++){
        cout <<"Generos Cadastrados. ID: " << i+1 << endl;
        cout <<"nome do Autor: " << vet[i].nome << endl;
    }
}


void salvarUsuario(Usuario vet[], int n){

    fstream meuArquivo;
    /*for(int i=0; i<posU; i++){
        vet[0].matricula = vet[i].matricula;
        strcpy(vet[0].nome, vet[i].nome);
        vet[0].tipo = vet[i].tipo;
    };*/
    meuArquivo.open("Usuario.bin", ios::out | ios::binary);
    if(meuArquivo.is_open()){
       meuArquivo.write((char *) vet, sizeof(Usuario)*n);
       meuArquivo.write((char *) &posU, sizeof(posU));
       meuArquivo.close();

       cout << "Informacoes do usuario gravadas com sucesso!\n";
    }
    else {
        cout << "Nao foi possivel acessar o 'arquivo.bin'\n";
    }
}

void salvarLivro(Livro vet[], int n){

    fstream meuArquivo;
    meuArquivo.open("Livro.bin", ios::out | ios::binary);
    if(meuArquivo.is_open()){
       meuArquivo.write((char *) vet, sizeof(Livro)*n);
       meuArquivo.write((char *) &posL, sizeof(posL));

       meuArquivo.close();

       cout << "Informacoes do usuario gravadas com sucesso!\n";
    }
    else {
        cout << "Nao foi possivel acessar o 'arquivo.bin'\n";
    }
}

void salvarGenero(Genero vet[], int n){

    fstream meuArquivo;
    meuArquivo.open("Genero.bin", ios::out | ios::binary);
    if(meuArquivo.is_open()){
       meuArquivo.write((char *) vet, sizeof(Genero)*n);
       meuArquivo.write((char *) &posG, sizeof(posG));

       meuArquivo.close();

       cout << "Informacoes do usuario gravadas com sucesso!\n";
    }
    else {
        cout << "Nao foi possivel acessar o 'arquivo.bin'\n";
    }
}



void carregarUsuario(Usuario vet[], int n){

    fstream meuArquivo;
    meuArquivo.open("Usuario.bin", ios::in | ios::binary);

     if(meuArquivo.is_open()){
       meuArquivo.read((char *) vet, sizeof(Usuario)*n);
       meuArquivo.read((char *) &posU, sizeof(posU));
       meuArquivo.close();

       cout << "Informacoes coletada com sucesso!\n";
    }
    else {
        cout << "Nao foi possivel acessar o 'arquivo.bin'\n";
    }

}

void carregarLivro(Livro vet[], int n){

    fstream meuArquivo;
    meuArquivo.open("Livro.bin", ios::in | ios::binary);

     if(meuArquivo.is_open()){
       meuArquivo.read((char *) vet, sizeof(Livro)*n);
       meuArquivo.read((char *) &posL, sizeof(posL));
       meuArquivo.close();

       cout << "Informacoes coletada com sucesso!\n";
    }
    else {
        cout << "Nao foi possivel acessar o 'arquivo.bin'\n";
    }

}

void carregarGenero(Genero vet[], int n){

    fstream meuArquivo;
    meuArquivo.open("Genero.bin", ios::in | ios::binary);

     if(meuArquivo.is_open()){
       meuArquivo.read((char *) vet, sizeof(Genero)*n);
       meuArquivo.read((char *) &posG, sizeof(posG));
       meuArquivo.close();

       cout << "Informacoes coletada com sucesso!\n";
    }
    else {
        cout << "Nao foi possivel acessar o 'arquivo.bin'\n";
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
    char g[100];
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
    cout <<"Digite o genero do livro: ";
    cin.ignore();
    cout <<"Deseja vincular o livro a algum usuario se sim digite 1 se nao digite 0: ";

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
void cadastrarG(Genero *a, Genero vet[]){
    cout <<"Digite um genero de livro: ";
    cin.ignore();
    cin >> a->nome;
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

void adGenero(Genero vet[], Genero g){
    vet[posG++] = g;
}


using namespace std;


int main(){


    Usuario esteUsuario;
    Usuario vetorUsuario[N];

    Livro esteLivro;
    Livro vetorLivro[N];

    Genero esteGenero;
    Genero vetorGenero[N];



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
                cadastrarG(&esteGenero, vetorGenero);
                adGenero(vetorGenero, esteGenero);
                break;
            case 4:
                mostrar(vetorUsuario, posU);
                break;
            case 5:
                mostrarL(vetorLivro);
                break;
            case 6:
                mostrarA(vetorGenero);
                break;
            case 7:
                Busca(vetorLivro);
                break;
            case 8:
                Relatorio(vetorLivro);
                break;
            case 9:
                salvarUsuario(vetorUsuario, N);
                salvarLivro(vetorLivro, N);
                salvarGenero(vetorGenero, N);
                break;
            case 10:
                carregarUsuario(vetorUsuario, N);
                carregarLivro(vetorLivro, N);
                carregarGenero(vetorGenero, N);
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
