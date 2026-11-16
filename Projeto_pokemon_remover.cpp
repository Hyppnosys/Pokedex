// ==========================================
// Aluno: Augusto Pimentel Boaventura Neto
// Matrícula: 2364
//
// Aluna: Ester Galafassi Silva
// Matrícula: 2289
//
// Aluno: Gustavo de Freitas Sousa
// Matrícula: 280
//
// Aluno: Roberto Márcio Vaz Rodrigues
// Matrícula: 419


#include <iostream>   // cin e cout (entrada e saida)
#include <iomanip>    // [NOVO] setw (colunas na listagem)
#include <list>       // std::list (lista duplamente encadeada)
#include <string>     // std::string
using namespace std;  // permite escrever cout em vez de std::cout

// ------------------------------------------
// ESTRUTURAS
// ------------------------------------------

// Aresta do grafo: uma estrada que sai de uma cidade
struct Estrada {
    int destino;        // codigo da cidade onde a estrada chega
    double distancia;   // peso da aresta
};

// Vertice do grafo: uma cidade
struct Cidade {
    int codigo;                 // identificador unico da cidade
    string nome;                // nome da cidade
    bool centroPokemon;         // true se a cidade tem Centro Pokemon
    list<Estrada> adjacentes;   // estradas que saem desta cidade
};

// Informacoes auxiliares usadas somente durante o Dijkstra
struct Caminho {
    int codigo;         // codigo da cidade
    double distancia;   // menor distancia encontrada ate agora
    int anterior;       // cidade de onde se chegou (para montar a rota)
    bool visitado;      // true quando a distancia ja e definitiva
};

// [NOVO] Dados de um Pokemon
struct Pokemon {
    string nome;
    int numero;   // numero do pokemon na Pokedex
    string tipo;
    int x;        // coordenada x no mapa
    int y;        // coordenada y no mapa
};

// [NOVO] No da arvore binaria de busca
struct No {
    Pokemon pokemon;   // dado guardado no no
    No *esquerda;      // subarvore com nomes MENORES
    No *direita;       // subarvore com nomes MAIORES
};

// ------------------------------------------
// CONSTANTES E VARIAVEIS GLOBAIS
// ------------------------------------------

// [NOVO] distancia de uma cidade que ainda nao foi alcancada no Dijkstra.
// Pode ser -1 porque toda distancia real e maior que zero.
// (substitui o antigo 1000000000.0, que podia ser menor que um caminho real)
const double NAO_ALCANCADA = -1;

list<Cidade> cidades;   // todas as cidades cadastradas (o grafo)

No *raizNome = NULL;    // [NOVO] raiz da arvore ordenada por nome (NULL = vazia)

// [NOVO] vira true quando a entrada acaba (Ctrl+Z ou fim do arquivo de teste).
// Depois disso nenhuma leitura espera mais nada e o menu termina.
bool fimDaEntrada = false;

// ------------------------------------------
// FUNCOES DE TEXTO
// ------------------------------------------

// [NOVO] remove os espacos do inicio e do fim do texto
// (assim " Pallet " e "Pallet" sao o mesmo nome)
string aparar(string texto) {

    size_t inicio = texto.find_first_not_of(" \t\r");

    // texto so com espacos
    if (inicio == string::npos) {
        return "";
    }

    size_t fim = texto.find_last_not_of(" \t\r");

    return texto.substr(inicio, fim - inicio + 1);
}

// [NOVO] devolve o texto com as letras A-Z trocadas por a-z
// (usada para comparar nomes sem diferenciar maiusculas de minusculas)
string minusculas(string texto) {

    size_t i;

    for (i = 0; i < texto.length(); i++) {

        if (texto[i] >= 'A' && texto[i] <= 'Z') {
            texto[i] = texto[i] - 'A' + 'a';
        }
    }

    return texto;
}

// [NOVO] padroniza um nome, como no pokedexx.cpp: tira os espacos das pontas
// e deixa a primeira letra de cada palavra maiuscula e o resto minusculo.
// Ex: "  pIKAchu " -> "Pikachu"   |   "mime jr" -> "Mime Jr"
//     "porygon-z" -> "Porygon-Z"  (o hifen tambem separa palavras)
// Assim "fogo" e "Fogo" viram o mesmo tipo.
// (letras acentuadas ficam como o usuario digitou)
string padronizarNome(string texto) {

    string resultado = minusculas(aparar(texto));
    bool inicioDePalavra = true;   // a proxima letra comeca uma palavra?
    size_t i;

    for (i = 0; i < resultado.length(); i++) {

        if (resultado[i] == ' ' || resultado[i] == '\t' || resultado[i] == '-') {

            inicioDePalavra = true;

        } else {

            // primeira letra da palavra: a-z vira A-Z
            if (inicioDePalavra && resultado[i] >= 'a' && resultado[i] <= 'z') {
                resultado[i] = resultado[i] - 'a' + 'A';
            }

            inicioDePalavra = false;
        }
    }

    return resultado;
}

// [ALTERADO] verifica se o nome possui pelo menos uma letra
// (usada tanto para cidades quanto para pokemons e tipos)
bool nomeValido(string nome) {

    // size_t e o mesmo tipo de nome.length() (evita aviso do compilador)
    size_t i;

    for (i = 0; i < nome.length(); i++) {

        // unsigned para que bytes acima de 127 nao fiquem negativos
        unsigned char caractere = (unsigned char)nome[i];

        // letra minuscula, maiuscula ou caractere acentuado (>= 128)
        if ((caractere >= 'a' && caractere <= 'z') ||
            (caractere >= 'A' && caractere <= 'Z') ||
            caractere >= 128) {

            return true;
        }
    }

    // nenhuma letra encontrada (ex: "123", "   " ou vazio)
    return false;
}

// ------------------------------------------
// LEITURA DE DADOS
// ------------------------------------------

// [NOVO] confere se a entrada acabou e guarda a resposta em fimDaEntrada.
// eof = chegou no fim da entrada; fail = a ultima leitura nao conseguiu ler nada.
// Sem isso os lacos de leitura ficariam repetindo para sempre.
bool entradaAcabou() {

    if (cin.eof() && cin.fail()) {
        fimDaEntrada = true;
    }

    return fimDaEntrada;
}

// [NOVO] Le uma linha inteira com getline (aceita espacos)
// e devolve o texto sem os espacos das pontas.
// Se a entrada ja acabou, nao pergunta nada e devolve "".
string lerLinha(string mensagem) {

    string linha = "";

    if (!fimDaEntrada) {

        cout << mensagem;
        getline(cin, linha);

        entradaAcabou();
    }

    return aparar(linha);
}

// [NOVO] Le um numero inteiro qualquer (pode ser negativo).
// Repete a pergunta ate o usuario digitar um numero valido.
int lerInteiroQualquer(string mensagem) {

    int valor = 0;
    string resto;
    bool valido = false;

    while (!valido && !fimDaEntrada) {

        cout << mensagem;
        cin >> valor;

        // cin.fail() fica verdadeiro quando o usuario digita algo que nao e numero
        if (cin.fail()) {

            cin.clear();           // limpa o estado de erro do cin
            getline(cin, resto);   // descarta o que foi digitado na linha

            if (!entradaAcabou()) {
                cout << "Entrada invalida! Digite um numero inteiro." << endl;
            }

        } else {

            // le o que sobrou na linha (inclusive o '\n');
            // assim "12abc" e recusado em vez de virar 12
            getline(cin, resto);

            if (aparar(resto) != "") {

                cout << "Entrada invalida! Digite apenas o numero." << endl;

            } else {

                valido = true;
            }
        }
    }

    return valor;
}

int lerInteiro(string mensagem, int minimo) {

    int valor = lerInteiroQualquer(mensagem);

    while (!fimDaEntrada && valor < minimo) {

        cout << "O valor deve ser maior ou igual a " << minimo << "." << endl;

        valor = lerInteiroQualquer(mensagem);
    }

    return valor;
}

bool lerDistancia(string mensagem, double &valor) {

    string resto;
    bool valido = false;

    cout << mensagem;
    cin >> valor;

    if (cin.fail()) {

        cin.clear();           // limpa o estado de erro do cin
        getline(cin, resto);   // descarta o que foi digitado na linha

        if (!entradaAcabou()) {
            cout << "Distancia invalida!" << endl;
        }

    } else {

        // le o que sobrou na linha; "10km" tambem e invalida
        getline(cin, resto);

        if (aparar(resto) != "") {

            cout << "Distancia invalida!" << endl;

        } else if (valor <= 0) {

            cout << "A distancia deve ser maior que zero." << endl;

        } else {

            valido = true;
        }
    }

    return valido;
}

bool lerSimNao(string mensagem) {

    bool resposta = false;
    bool respondeu = false;

    while (!respondeu && !fimDaEntrada) {

        string texto = minusculas(lerLinha(mensagem));

        if (texto == "s" || texto == "sim") {

            resposta = true;
            respondeu = true;

        } else if (texto == "n" || texto == "nao") {

            resposta = false;
            respondeu = true;

        } else if (!fimDaEntrada) {

            cout << "Opcao invalida! Digite s ou n." << endl;
        }
    }

    return resposta;
}

// ------------------------------------------
// FUNCOES AUXILIARES DE CIDADES E ESTRADAS
// ------------------------------------------

// Procura uma cidade pelo codigo (busca linear).
// Retorna um iterador para a cidade ou cidades.end() se nao existir.
list<Cidade>::iterator procurarCidade(int codigo) {

    list<Cidade>::iterator it;

    // percorre a lista do inicio ao fim
    for (it = cidades.begin(); it != cidades.end(); it++) {

        if (it->codigo == codigo) {
            return it;   // encontrou
        }
    }

    return cidades.end();   // nao encontrou
}

bool nomeExiste(string nome) {

    list<Cidade>::iterator it;

    for (it = cidades.begin(); it != cidades.end(); it++) {

        if (minusculas(it->nome) == minusculas(nome)) {
            return true;
        }
    }

    return false;
}

// verifica se uma estrada ja existe
// (basta olhar um sentido, pois toda estrada e gravada nos dois)
bool estradaExiste(int cidade1, int cidade2) {

    list<Cidade>::iterator it;
    list<Estrada>::iterator e;

    it = procurarCidade(cidade1);

    // se a cidade nao existe, a estrada tambem nao
    if (it == cidades.end()) {
        return false;
    }

    // procura nas estradas da cidade1 alguma que va para a cidade2
    for (e = it->adjacentes.begin(); e != it->adjacentes.end(); e++) {

        if (e->destino == cidade2) {
            return true;
        }
    }

    return false;
}

// ------------------------------------------
// OPCAO a: CADASTRAR CIDADE
// ------------------------------------------

// Se a entrada acabar no meio do cadastro, nada e cadastrado.
void cadastrarCidade() {

    Cidade novaCidade;
    bool nomeCorreto = false;  // controla o laco de leitura do nome

    // codigo nao pode ser negativo (o -1 e usado como "nenhuma cidade")
    novaCidade.codigo = lerInteiro("Codigo da cidade: ", 0);

    if (!fimDaEntrada) {

        // nao permite dois codigos iguais
        if (procurarCidade(novaCidade.codigo) != cidades.end()) {

            cout << "Esse codigo ja esta cadastrado." << endl;

        } else {

            // repete ate o nome ser valido e ainda nao cadastrado
            while (!nomeCorreto && !fimDaEntrada) {

                novaCidade.nome = lerLinha("Nome da cidade: ");

                if (fimDaEntrada) {

                    // a entrada acabou: o laco termina sem mensagem

                } else if (!nomeValido(novaCidade.nome)) {

                    cout << "Nome invalido! Digite um nome com letras." << endl;

                } else if (nomeExiste(novaCidade.nome)) {

                    cout << "Essa cidade ja esta cadastrada." << endl;

                } else {

                    nomeCorreto = true;
                }
            }

            novaCidade.centroPokemon = lerSimNao("Existe Centro Pokemon? (s/n): ");

            if (!fimDaEntrada) {

                // adiciona a cidade no fim da lista
                cidades.push_back(novaCidade);

                cout << "Cidade cadastrada com sucesso!" << endl;
            }
        }
    }
}

// ------------------------------------------
// OPCAO b: CADASTRAR ESTRADA
// ------------------------------------------

void cadastrarEstrada() {

    int cidade1 = lerInteiro("Codigo da primeira cidade: ", 0);
    int cidade2 = lerInteiro("Codigo da segunda cidade: ", 0);

    list<Cidade>::iterator primeira = procurarCidade(cidade1);
    list<Cidade>::iterator segunda = procurarCidade(cidade2);

    if (fimDaEntrada) {

        // a entrada acabou: nao cadastra nada

    } else if (primeira == cidades.end() || segunda == cidades.end()) {

        // as duas cidades precisam existir
        cout << "Uma das cidades nao foi encontrada." << endl;

    } else if (cidade1 == cidade2) {

        // impede estrada entre a mesma cidade
        cout << "Nao e possivel cadastrar estrada para a mesma cidade." << endl;

    } else if (estradaExiste(cidade1, cidade2)) {

        // impede estrada duplicada
        cout << "Essa estrada ja esta cadastrada." << endl;

    } else {

        double distancia;

        // distancia invalida: nao cadastra e volta ao menu
        if (lerDistancia("Distancia da estrada: ", distancia)) {

            // dois sentidos: grava A -> B e B -> A (grafo nao direcionado)
            Estrada novaEstrada;

            // sentido cidade1 -> cidade2
            novaEstrada.destino = cidade2;
            novaEstrada.distancia = distancia;

            primeira->adjacentes.push_back(novaEstrada);   // push_back COPIA a estrada

            // reaproveita a variavel para o sentido cidade2 -> cidade1
            novaEstrada.destino = cidade1;

            segunda->adjacentes.push_back(novaEstrada);

            cout << "Estrada cadastrada com sucesso!" << endl;
        }
    }
}

// ------------------------------------------
// OPCAO c: CENTRO POKEMON MAIS PROXIMO (DIJKSTRA)
// ------------------------------------------

// Procura o Caminho de uma cidade na lista auxiliar do Dijkstra.
// A lista e passada por referencia (&) para nao ser copiada.
list<Caminho>::iterator procurarCaminho(list<Caminho> &caminhos, int codigo) {

    list<Caminho>::iterator it;

    for (it = caminhos.begin(); it != caminhos.end(); it++) {

        if (it->codigo == codigo) {
            return it;
        }
    }

    return caminhos.end();
}

int dijkstra(int inicio, list<Caminho> &caminhos) {

    int atual;                    // cidade sendo processada
    int menorCodigo;              // cidade nao visitada com menor distancia
    double menorDistancia = 0;    // distancia dessa cidade
    int centro = -1;              // -1 = nenhum centro encontrado ainda

    // --- preparacao: um Caminho para cada cidade ---
    list<Cidade>::iterator c;

    for (c = cidades.begin(); c != cidades.end(); c++) {

        Caminho novo;

        novo.codigo = c->codigo;
        novo.distancia = NAO_ALCANCADA;   // ainda nao alcancada
        novo.anterior = -1;               // ainda sem cidade anterior
        novo.visitado = false;

        caminhos.push_back(novo);
    }

    // a cidade de partida esta a distancia zero dela mesma
    procurarCaminho(caminhos, inicio)->distancia = 0;

    // --- laco principal do Dijkstra ---
    while (true) {

        menorCodigo = -1;

        list<Caminho>::iterator it;

        // cidade nao visitada com menor distancia (passo guloso).
        // Cidades nao alcancadas (NAO_ALCANCADA, que e negativa) nunca sao escolhidas.
        // (usa >= 0 em vez de != -1: comparar double com == ou != nao e seguro)
        for (it = caminhos.begin(); it != caminhos.end(); it++) {

            if (!it->visitado && it->distancia >= 0) {

                // a primeira encontrada ou uma mais perto que a atual
                if (menorCodigo == -1 || it->distancia < menorDistancia) {

                    menorDistancia = it->distancia;
                    menorCodigo = it->codigo;
                }
            }
        }

        // nao sobrou cidade alcancavel: termina a busca
        if (menorCodigo == -1) {
            break;
        }

        atual = menorCodigo;

        // a partir daqui a distancia da cidade atual e definitiva
        list<Caminho>::iterator caminhoAtual = procurarCaminho(caminhos, atual);

        caminhoAtual->visitado = true;

        list<Cidade>::iterator cidadeAtual = procurarCidade(atual);

        // a primeira cidade com centro a ser visitada e a mais proxima
        // (a propria cidade de partida nao conta)
        if (cidadeAtual->centroPokemon && atual != inicio) {

            centro = atual;

            break;
        }

        // percorre as estradas da cidade atual
        list<Estrada>::iterator e;

        for (e = cidadeAtual->adjacentes.begin();
             e != cidadeAtual->adjacentes.end(); e++) {

            list<Caminho>::iterator vizinho =
                procurarCaminho(caminhos, e->destino);

            // distancia passando pela cidade atual
            double novaDistancia =
                caminhoAtual->distancia + e->distancia;

            // atualiza a menor distancia (relaxamento da aresta):
            // vizinho ainda nao alcancado ou caminho novo mais curto
            if (!vizinho->visitado &&
                (vizinho->distancia < 0 ||
                 novaDistancia < vizinho->distancia)) {

                vizinho->distancia = novaDistancia;
                vizinho->anterior = atual;   // chegou no vizinho pela atual
            }
        }
    }

    return centro;
}


list<int> montarRota(list<Caminho> &caminhos, int inicio, int destino) {

    list<int> rota;
    int atual = destino;

    while (atual != inicio) {

        rota.push_front(atual);

        atual = procurarCaminho(caminhos, atual)->anterior;
    }

    rota.push_front(inicio);

    return rota;
}


void imprimirRota(list<int> &rota) {

    list<int>::iterator r;

    cout << "Rota: ";

    for (r = rota.begin(); r != rota.end(); r++) {

        cout << *r;

        // so imprime a seta se nao for o ultimo elemento
        list<int>::iterator proximo = r;
        proximo++;

        if (proximo != rota.end()) {
            cout << " -> ";
        }
    }

    cout << endl;
}

// devolve a distancia da estrada entre as cidades a e b
double distanciaEstrada(int a, int b) {

    double distancia = 0;

    list<Cidade>::iterator cidade = procurarCidade(a);
    list<Estrada>::iterator e;

    for (e = cidade->adjacentes.begin(); e != cidade->adjacentes.end(); e++) {

        if (e->destino == b) {
            distancia = e->distancia;
        }
    }

    return distancia;
}

// Desenha o caminho no terminal, uma cidade embaixo da outra,
// com a distancia de cada estrada entre elas. Exemplo:

void desenharCaminho(list<int> &rota) {

    list<int>::iterator r;

    cout << endl << "Desenho do caminho:" << endl << endl;

    for (r = rota.begin(); r != rota.end(); r++) {

        list<Cidade>::iterator cidade = procurarCidade(*r);

        // proxima cidade da rota (rota.end() se esta for a ultima)
        list<int>::iterator proximo = r;
        proximo++;

        cout << "  [" << cidade->codigo << "] " << cidade->nome;

        if (r == rota.begin()) {
            cout << "  (partida)";
        }

        if (proximo == rota.end()) {
            cout << "  (Centro Pokemon)";
        }

        cout << endl;

        // seta com a distancia ate a proxima cidade
        if (proximo != rota.end()) {

            cout << "   |" << endl;
            cout << "   | " << distanciaEstrada(*r, *proximo) << endl;
            cout << "   v" << endl;
        }
    }

    cout << endl;
}


void buscarCentroPokemon() {

    int inicio = lerInteiro("Codigo da cidade atual: ", 0);

    list<Cidade>::iterator cidadeInicial = procurarCidade(inicio);

    if (fimDaEntrada) {

        // a entrada acabou: nao busca nada

    } else if (cidadeInicial == cidades.end()) {

        cout << "Cidade nao encontrada." << endl;

    } else {

        // a propria cidade nao conta como resposta; avisa o usuario
        if (cidadeInicial->centroPokemon) {
            cout << "A cidade atual ja tem Centro Pokemon. Procurando o mais proximo em outra cidade..." << endl;
        }

        list<Caminho> caminhos;

        int centro = dijkstra(inicio, caminhos);

        if (centro == -1) {

            cout << "Nenhum Centro Pokemon alcancavel a partir desta cidade." << endl;

        } else {

            list<int> rota = montarRota(caminhos, inicio, centro);
            double distancia = procurarCaminho(caminhos, centro)->distancia;

            cout << "Centro Pokemon encontrado na cidade " << centro << endl;
            cout << "Distancia total: " << distancia << endl;

            imprimirRota(rota);

            if (lerSimNao("Deseja ver o desenho do caminho? (s/n): ")) {
                desenharCaminho(rota);
            }
        }
    }
}


// A ordem e alfabetica sem diferenciar maiusculas de minusculas:
// "abra" fica antes de "Zubat" e "pikachu" e o mesmo que "Pikachu".

// procura um pokemon pelo nome na arvore.
// Retorna o no encontrado ou NULL se nao existir.
No* buscarPorNome(No *raiz, string nome) {

    // arvore vazia (nao achou) ou achou o nome
    if (raiz == NULL || minusculas(raiz->pokemon.nome) == minusculas(nome)) {
        return raiz;
    }

    // nome menor: so pode estar a esquerda
    if (minusculas(nome) < minusculas(raiz->pokemon.nome)) {
        return buscarPorNome(raiz->esquerda, nome);
    }

    // nome maior: so pode estar a direita
    return buscarPorNome(raiz->direita, nome);
}

// procura o pokemon que usa esse numero (ou NULL se ninguem usa).
// A arvore e ordenada por nome, nao por numero,
// entao e preciso olhar todos os nos.
No* buscarPorNumero(No *raiz, int numero) {

    // arvore vazia: nao achou
    if (raiz == NULL) {
        return NULL;
    }

    if (raiz->pokemon.numero == numero) {
        return raiz;
    }

    // procura primeiro na esquerda
    No *achado = buscarPorNumero(raiz->esquerda, numero);

    // se nao achou, procura na direita
    if (achado == NULL) {
        achado = buscarPorNumero(raiz->direita, numero);
    }

    return achado;
}
// Usado para sugerir o proximo numero livre
int maiorNumero(No *raiz) {

    if (raiz == NULL) {
        return 0;
    }

    int maior = raiz->pokemon.numero;
    int esquerda = maiorNumero(raiz->esquerda);
    int direita = maiorNumero(raiz->direita);

    if (esquerda > maior) {
        maior = esquerda;
    }

    if (direita > maior) {
        maior = direita;
    }

    return maior;
}

// insere um pokemon na arvore ordenada por nome.
// Retorna a raiz da subarvore (que muda quando a subarvore estava vazia).
No* inserirPorNome(No *raiz, Pokemon pokemon) {

    // chegou em uma posicao vazia: cria o novo no aqui
    if (raiz == NULL) {

        No *novo = new No;   // aloca o no na memoria

        novo->pokemon = pokemon;
        novo->esquerda = NULL;
        novo->direita = NULL;

        return novo;
    }

    string nome = minusculas(pokemon.nome);
    string nomeRaiz = minusculas(raiz->pokemon.nome);

    if (nome < nomeRaiz) {

        // nome menor: insere na subarvore esquerda
        raiz->esquerda = inserirPorNome(raiz->esquerda, pokemon);

    } else if (nome > nomeRaiz) {

        // nome maior: insere na subarvore direita
        raiz->direita = inserirPorNome(raiz->direita, pokemon);
    }

    // nome igual: nao insere repetido
    return raiz;
}

// remove o pokemon com esse nome e devolve a nova raiz da subarvore.
// A funcao devolve No* porque remover um no pode mudar quem e a raiz
// da subarvore; assim o pai ja fica apontando para o no certo.
// "removido" (por referencia) avisa quem chamou se o pokemon existia.
No* removerPorNome(No *raiz, string nome, bool &removido) {

    // arvore vazia ou nome nao encontrado
    if (raiz == NULL) {
        return NULL;
    }

    string chave = minusculas(nome);
    string chaveRaiz = minusculas(raiz->pokemon.nome);

    if (chave < chaveRaiz) {

        // procura na esquerda e atualiza o ponteiro do filho esquerdo
        raiz->esquerda = removerPorNome(raiz->esquerda, nome, removido);

    } else if (chave > chaveRaiz) {

        // procura na direita e atualiza o ponteiro do filho direito
        raiz->direita = removerPorNome(raiz->direita, nome, removido);

    } else {

        // encontrou o pokemon
        removido = true;

        // caso 1 e 2: nenhum filho ou so filho a direita
        // (o filho direito, que pode ser NULL, ocupa o lugar do no)
        if (raiz->esquerda == NULL) {

            No *filho = raiz->direita;
            delete raiz;   // libera a memoria do no removido

            return filho;
        }

        // caso 2: so filho a esquerda
        if (raiz->direita == NULL) {

            No *filho = raiz->esquerda;
            delete raiz;

            return filho;
        }

        // caso 3: dois filhos, procura o sucessor
        // (o menor nome da subarvore direita = o mais a esquerda dela)
        No *sucessor = raiz->direita;

        while (sucessor->esquerda != NULL) {
            sucessor = sucessor->esquerda;
        }

        // copia o sucessor para este no e remove o sucessor da direita
        // (o sucessor nao tem filho esquerdo, entao cai no caso 1 ou 2)
        raiz->pokemon = sucessor->pokemon;
        raiz->direita = removerPorNome(raiz->direita, sucessor->pokemon.nome, removido);
    }

    return raiz;
}

// percurso em ordem (esquerda, no, direita): visita os nomes
// em ordem alfabetica crescente.
void imprimirEmOrdem(No *raiz, int &contador) {

    if (raiz != NULL) {

        imprimirEmOrdem(raiz->esquerda, contador);

        cout << left << setw(16) << raiz->pokemon.nome
             << setw(8) << raiz->pokemon.numero
             << setw(14) << raiz->pokemon.tipo
             << "(" << raiz->pokemon.x << ", " << raiz->pokemon.y << ")" << endl;

        contador++;

        imprimirEmOrdem(raiz->direita, contador);
    }
}

// libera a memoria de todos os nos (percurso pos-ordem:
// os filhos sao apagados antes do pai)
void liberarArvore(No *raiz) {

    if (raiz != NULL) {

        liberarArvore(raiz->esquerda);
        liberarArvore(raiz->direita);

        delete raiz;
    }
}

// Cadastra Pokemon (se a entrada acabar no meio, nada e cadastrado)
void cadastrarPokemon() {

    Pokemon novoPokemon;
    bool nomeCorreto = false;
    bool numeroCorreto = false;

    // repete ate o nome ser valido e ainda nao cadastrado
    while (!nomeCorreto && !fimDaEntrada) {

        // padroniza antes de verificar: "pikachu" vira "Pikachu"
        novoPokemon.nome = padronizarNome(lerLinha("Nome do Pokemon: "));

        if (fimDaEntrada) {

            // a entrada acabou: o laco termina sem mensagem

        } else if (!nomeValido(novoPokemon.nome)) {

            cout << "Nome invalido! Digite um nome com letras." << endl;

        } else if (buscarPorNome(raizNome, novoPokemon.nome) != NULL) {

            cout << "Esse Pokemon ja esta cadastrado." << endl;

        } else {

            nomeCorreto = true;
        }
    }

    // repete ate o numero ser positivo e ainda nao usado
    while (!numeroCorreto && !fimDaEntrada) {

        novoPokemon.numero = lerInteiro("Numero do Pokemon: ", 1);

        if (fimDaEntrada) {

            // a entrada acabou: o laco termina sem mensagem

        } else {

            No *dono = buscarPorNumero(raizNome, novoPokemon.numero);

            if (dono != NULL) {

                
                cout << "Esse numero ja pertence a " << dono->pokemon.nome
                     << ". Proximo numero livre: " << maiorNumero(raizNome) + 1 << endl;

            } else {

                numeroCorreto = true;
            }
        }
    }

    // repete ate o tipo ter pelo menos uma letra
    novoPokemon.tipo = padronizarNome(lerLinha("Tipo do Pokemon: "));

    while (!fimDaEntrada && !nomeValido(novoPokemon.tipo)) {

        cout << "Tipo invalido! Digite um tipo com letras." << endl;

        novoPokemon.tipo = padronizarNome(lerLinha("Tipo do Pokemon: "));
    }

    // coordenadas podem ser negativas
    novoPokemon.x = lerInteiroQualquer("Coordenada x: ");
    novoPokemon.y = lerInteiroQualquer("Coordenada y: ");

    if (!fimDaEntrada) {

        // insere na arvore; a raiz muda quando a arvore estava vazia
        raizNome = inserirPorNome(raizNome, novoPokemon);

        cout << "Pokemon cadastrado com sucesso!" << endl;
    }
}


// Remove Pokemon
void removerPokemon() {

    bool removido = false;   // vira true se o pokemon for encontrado

    string nome = lerLinha("Nome do Pokemon: ");

    if (!fimDaEntrada) {

        // a raiz pode mudar (ex: quando o pokemon removido e a propria raiz)
        raizNome = removerPorNome(raizNome, nome, removido);

        if (removido) {

            cout << "Pokemon removido com sucesso!" << endl;

        } else {

            cout << "Pokemon nao encontrado." << endl;
        }
    }
}


// Lista Pokemon por nome
void listarPokemonsPorNome() {

    if (raizNome == NULL) {

        cout << "Nenhum Pokemon cadastrado." << endl;

    } else {

        cout << left << setw(16) << "Nome" << setw(8) << "Numero"
             << setw(14) << "Tipo" << "Localizacao (x, y)" << endl;

        int contador = 0;

        imprimirEmOrdem(raizNome, contador);

        cout << "Total: " << contador << " Pokemons." << endl;
    }
}


// ------------------------------------------
// OPCAO g: LISTAR POR ORDEM ALFABETICA DE TIPO
// ------------------------------------------

// A arvore principal e ordenada pelo nome, entao nao serve para listar por tipo.
// Por isso a opcao g monta, na hora, uma segunda arvore binaria de busca
// ordenada pelo tipo, imprime essa arvore em ordem e depois a apaga.
// O cadastro e a remocao continuam mexendo somente na arvore por nome.

// decide a ordem na arvore por tipo: primeiro compara o tipo;
// se o tipo for igual, desempata pelo nome (que nunca se repete)
bool vemAntesPorTipo(Pokemon a, Pokemon b) {

    string tipoA = minusculas(a.tipo);
    string tipoB = minusculas(b.tipo);

    if (tipoA != tipoB) {
        return tipoA < tipoB;
    }

    return minusculas(a.nome) < minusculas(b.nome);
}

// insere o pokemon na arvore ordenada por tipo.
// Funciona igual ao inserirPorNome, so que usando vemAntesPorTipo.
No* inserirPorTipo(No *raiz, Pokemon pokemon) {

    // chegou em uma posicao vazia: cria o novo no aqui
    if (raiz == NULL) {

        No *novo = new No;

        novo->pokemon = pokemon;
        novo->esquerda = NULL;
        novo->direita = NULL;

        return novo;
    }

    if (vemAntesPorTipo(pokemon, raiz->pokemon)) {

        raiz->esquerda = inserirPorTipo(raiz->esquerda, pokemon);

    } else {

        raiz->direita = inserirPorTipo(raiz->direita, pokemon);
    }

    return raiz;
}

// percorre a arvore por nome e insere uma copia de cada pokemon
// na arvore por tipo. Devolve a raiz atualizada da arvore por tipo.
// ("origem" e um no da arvore por nome; o nome e diferente da variavel
// global raizNome para nao esconde-la dentro da funcao)
No* copiarParaArvoreTipo(No *origem, No *raizTipo) {

    if (origem != NULL) {

        raizTipo = inserirPorTipo(raizTipo, origem->pokemon);
        raizTipo = copiarParaArvoreTipo(origem->esquerda, raizTipo);
        raizTipo = copiarParaArvoreTipo(origem->direita, raizTipo);
    }

    return raizTipo;
}

// Lista Pokemon por tipo (pokemons do mesmo tipo saem em ordem de nome)
void listarPokemonsPorTipo() {

    if (raizNome == NULL) {

        cout << "Nenhum Pokemon cadastrado." << endl;

    } else {

        No *raizTipo = copiarParaArvoreTipo(raizNome, NULL);

        cout << left << setw(16) << "Nome" << setw(8) << "Numero"
             << setw(14) << "Tipo" << "Localizacao (x, y)" << endl;

        int contador = 0;

        // o percurso em ordem da arvore por tipo ja sai ordenado por tipo
        imprimirEmOrdem(raizTipo, contador);

        cout << "Total: " << contador << " Pokemons." << endl;

        // a arvore por tipo era so para a listagem: libera a memoria dela
        liberarArvore(raizTipo);
    }
}

// ------------------------------------------
// OPCAO h: CONTAR POKEMONS DE UM TIPO
// ------------------------------------------

// percorre a arvore inteira e conta os pokemons do tipo procurado.
// Como a arvore e ordenada por nome, e preciso olhar todos os nos.
int contarTipo(No *raiz, string tipo) {

    if (raiz == NULL) {
        return 0;
    }

    int quantidade = contarTipo(raiz->esquerda, tipo) +
                     contarTipo(raiz->direita, tipo);

    if (minusculas(raiz->pokemon.tipo) == minusculas(tipo)) {
        quantidade++;
    }

    return quantidade;
}

// Pergunta um tipo e mostra quantos pokemons cadastrados sao desse tipo.
// O tipo e padronizado como no cadastro: "fogo" e "FOGO" contam como "Fogo".
void contarPokemonsPorTipo() {

    if (raizNome == NULL) {

        cout << "Nenhum Pokemon cadastrado." << endl;

    } else {

        string tipo = padronizarNome(lerLinha("Tipo do Pokemon: "));

        // repete ate o tipo ter pelo menos uma letra
        while (!fimDaEntrada && !nomeValido(tipo)) {

            cout << "Tipo invalido! Digite um tipo com letras." << endl;

            tipo = padronizarNome(lerLinha("Tipo do Pokemon: "));
        }

        if (!fimDaEntrada) {

            cout << "Pokemons do tipo " << tipo << ": "
                 << contarTipo(raizNome, tipo) << endl;
        }
    }
}

// ------------------------------------------
// OPCAO i: POKEMONS EM UM RAIO DE 100 METROS
// ------------------------------------------

// raio da busca da opcao i, em metros (1 unidade do mapa = 1 metro)
const int RAIO_BUSCA = 100;

// diz se o pokemon esta a ate RAIO_BUSCA metros da posicao (x, y).
// Para nao precisar de raiz quadrada (sqrt, da biblioteca cmath), compara
// os quadrados: dx * dx + dy * dy <= raio * raio.
// As contas sao em double para nao estourar o limite do int.
bool estaNoRaio(Pokemon pokemon, int x, int y) {

    double dx = (double)pokemon.x - x;
    double dy = (double)pokemon.y - y;

    return dx * dx + dy * dy <= (double)RAIO_BUSCA * RAIO_BUSCA;
}

// conta quantos pokemons estao no raio (percorre a arvore inteira)
int contarProximos(No *raiz, int x, int y) {

    if (raiz == NULL) {
        return 0;
    }

    int quantidade = contarProximos(raiz->esquerda, x, y) +
                     contarProximos(raiz->direita, x, y);

    if (estaNoRaio(raiz->pokemon, x, y)) {
        quantidade++;
    }

    return quantidade;
}

// percorre a arvore em ordem e mostra os pokemons que estao no raio
// (por isso eles saem em ordem alfabetica de nome)
void mostrarProximos(No *raiz, int x, int y) {

    if (raiz != NULL) {

        mostrarProximos(raiz->esquerda, x, y);

        if (estaNoRaio(raiz->pokemon, x, y)) {

            cout << left << setw(16) << raiz->pokemon.nome
                 << setw(8) << raiz->pokemon.numero
                 << setw(14) << raiz->pokemon.tipo
                 << "(" << raiz->pokemon.x << ", " << raiz->pokemon.y << ")" << endl;
        }

        mostrarProximos(raiz->direita, x, y);
    }
}

// Pede a localizacao atual da Pokedex e mostra quantos pokemons
// estao em um raio de 100 metros dela (coordenadas podem ser negativas).
void encontrarPokemonsProximos() {

    if (raizNome == NULL) {

        cout << "Nenhum Pokemon cadastrado." << endl;

    } else {

        int x = lerInteiroQualquer("Localizacao atual x: ");
        int y = lerInteiroQualquer("Localizacao atual y: ");

        if (!fimDaEntrada) {

            int quantidade = contarProximos(raizNome, x, y);

            if (quantidade == 0) {

                cout << "Nenhum Pokemon em um raio de " << RAIO_BUSCA
                     << " metros." << endl;

            } else {

                cout << left << setw(16) << "Nome" << setw(8) << "Numero"
                     << setw(14) << "Tipo" << "Localizacao (x, y)" << endl;

                mostrarProximos(raizNome, x, y);

                cout << "Total: " << quantidade << " Pokemons em um raio de "
                     << RAIO_BUSCA << " metros." << endl;
            }
        }
    }
}


// MENU
void menu() {

    bool sair = false;

    while (!sair && !fimDaEntrada) {

        cout << endl;
        cout << "================== POKEDEX ====================" << endl;
        cout << "a. Cadastrar cidade" << endl;
        cout << "b. Cadastrar estrada" << endl;
        cout << "c. Buscar centro Pokemon mais proximo" << endl;
        cout << "d. Cadastrar Pokemon" << endl;
        cout << "e. Remover Pokemon" << endl;
        cout << "f. Listar Pokemons (ordem alfabetica de nome)" << endl;
        cout << "g. Listar Pokemons (ordem alfabetica de tipo)" << endl;
        cout << "h. Contar Pokemons de um tipo" << endl;
        cout << "i. Encontrar Pokemons proximos (raio de 100 metros)" << endl;
        cout << "s. Sair" << endl;

        // getline le a linha inteira: "abc" e recusado em vez de virar 'a';
        // minusculas faz "A" e "a" valerem a mesma opcao
        string opcao = minusculas(lerLinha("Escolha uma opcao: "));

        if (opcao.length() != 1) {
            opcao = "?";   // vazio ou mais de uma letra: cai no "default" (invalida)
        }

        if (!fimDaEntrada) {

            switch (opcao[0]) {

                case 'a': cadastrarCidade();           break;
                case 'b': cadastrarEstrada();          break;
                case 'c': buscarCentroPokemon();       break;
                case 'd': cadastrarPokemon();          break;
                case 'e': removerPokemon();            break;
                case 'f': listarPokemonsPorNome();     break;
                case 'g': listarPokemonsPorTipo();     break;
                case 'h': contarPokemonsPorTipo();     break;
                case 'i': encontrarPokemonsProximos(); break;

                case 's':
                    cout << "Encerrando a Pokedex..." << endl;
                    sair = true;
                    break;

                default:
                    cout << "Opcao invalida!" << endl;
            }
        }
    }

    if (fimDaEntrada) {
        cout << endl << "Fim da entrada. Encerrando a Pokedex..." << endl;
    }
}

// Ponto de entrada do programa
int main() {

    // mostra ate 15 algarismos nas distancias. Sem isso o cout usa so 6
    // e 1500000.5 apareceria como "1.5e+06" (arredondado e em notacao cientifica)
    cout << setprecision(15);

    menu();

    // libera a memoria de todos os Pokemons antes de terminar
    // (vale tanto para a saida pelo "s" quanto para o fim da entrada)
    liberarArvore(raizNome);
    raizNome = NULL;

    return 0;
}
