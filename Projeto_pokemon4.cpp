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
// ==========================================

#include <iostream>
#include <iomanip>    
#include <list>
#include <string>
using namespace std;


// Aresta do grafo: uma estrada que sai de uma cidade
struct Estrada {
    int destino;
    double distancia;
};

// Vertice do grafo: uma cidade
struct Cidade {
    int codigo;
    string nome;
    bool centroPokemon;
    list<Estrada> adjacentes;
};

// Informacoes auxiliares usadas somente durante o Dijkstra
struct Caminho {
    int codigo;
    double distancia;   // menor distancia encontrada ate agora
    int anterior;       // cidade de onde se chegou (para montar a rota)
    bool visitado;      // true quando a distancia ja e definitiva
};

struct Pokemon {
    string nome;
    int numero;
    string tipo;
    int x;
    int y;
};

// No da arvore binaria de busca
struct No {
    Pokemon pokemon;
    No *esquerda;      // nomes menores
    No *direita;       // nomes maiores
};


const double NAO_ALCANCADA = -1;

list<Cidade> cidades;   // o grafo

No *raizNome = NULL;    // raiz da arvore ordenada por nome (NULL = vazia)

// Vira true quando a entrada acaba (Ctrl+Z / fim do arquivo de teste).
bool fimDaEntrada = false;

// Remove os espacos do inicio e do fim
string aparar(string texto) {

    size_t inicio = texto.find_first_not_of(" \t\r");

    if (inicio == string::npos) {
        return "";
    }

    size_t fim = texto.find_last_not_of(" \t\r");

    return texto.substr(inicio, fim - inicio + 1);
}

// Troca A-Z por a-z (para comparar nomes sem diferenciar maiusculas)
string minusculas(string texto) {

    size_t i;

    for (i = 0; i < texto.length(); i++) {

        if (texto[i] >= 'A' && texto[i] <= 'Z') {
            texto[i] = texto[i] - 'A' + 'a';
        }
    }

    return texto;
}

// Padroniza um nome: primeira letra de cada palavra maiuscula e o resto minusculo
string padronizarNome(string texto) {

    string resultado = minusculas(aparar(texto));
    bool inicioDePalavra = true;
    size_t i;

    for (i = 0; i < resultado.length(); i++) {

        if (resultado[i] == ' ' || resultado[i] == '\t' || resultado[i] == '-') {

            inicioDePalavra = true;

        } else {

            if (inicioDePalavra && resultado[i] >= 'a' && resultado[i] <= 'z') {
                resultado[i] = resultado[i] - 'a' + 'A';
            }

            inicioDePalavra = false;
        }
    }

    return resultado;
}

// Verifica se o nome tem pelo menos uma letra
bool nomeValido(string nome) {

    size_t i;

    for (i = 0; i < nome.length(); i++) {

        // para que bytes acima de 127 nao fiquem negativos
        unsigned char caractere = (unsigned char)nome[i];

        // letra ou caractere acentuado (>= 128)
        if ((caractere >= 'a' && caractere <= 'z') ||
            (caractere >= 'A' && caractere <= 'Z') ||
            caractere >= 128) {

            return true;
        }
    }

    return false;
}

// Confere se a entrada acabou e guarda em fimDaEntrada
bool entradaAcabou() {

    if (cin.eof() && cin.fail()) {
        fimDaEntrada = true;
    }

    return fimDaEntrada;
}

// Le uma linha inteira
string lerLinha(string mensagem) {

    string linha = "";

    if (!fimDaEntrada) {

        cout << mensagem;
        getline(cin, linha);

        entradaAcabou();
    }

    return aparar(linha);
}

// Le um inteiro qualquer (pode ser negativo)
int lerInteiroQualquer(string mensagem) {

    int valor = 0;
    string resto;
    bool valido = false;

    while (!valido && !fimDaEntrada) {

        cout << mensagem;
        cin >> valor;

        if (cin.fail()) {

            cin.clear();           // limpa o estado de erro do cin
            getline(cin, resto);   // descarta a linha digitada

            if (!entradaAcabou()) {
                cout << "Entrada invalida! Digite um numero inteiro." << endl;
            }

        } else {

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

// Le um inteiro maior ou igual a "minimo"
int lerInteiro(string mensagem, int minimo) {

    int valor = lerInteiroQualquer(mensagem);

    while (!fimDaEntrada && valor < minimo) {

        cout << "O valor deve ser maior ou igual a " << minimo << "." << endl;

        valor = lerInteiroQualquer(mensagem);
    }

    return valor;
}

// Le uma distancia (> 0). Devolve false se for invalida.
bool lerDistancia(string mensagem, double &valor) {

    string resto;
    bool valido = false;

    cout << mensagem;
    cin >> valor;

    if (cin.fail()) {

        cin.clear();
        getline(cin, resto);

        if (!entradaAcabou()) {
            cout << "Distancia invalida!" << endl;
        }

    } else {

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

// Busca linear pelo codigo. Retorna cidades.end() se nao existir.
list<Cidade>::iterator procurarCidade(int codigo) {

    list<Cidade>::iterator it;

    for (it = cidades.begin(); it != cidades.end(); it++) {

        if (it->codigo == codigo) {
            return it;
        }
    }

    return cidades.end();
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

// Basta olhar um sentido, pois toda estrada e gravada nos dois
bool estradaExiste(int cidade1, int cidade2) {

    list<Cidade>::iterator it;
    list<Estrada>::iterator e;

    it = procurarCidade(cidade1);

    if (it == cidades.end()) {
        return false;
    }

    for (e = it->adjacentes.begin(); e != it->adjacentes.end(); e++) {

        if (e->destino == cidade2) {
            return true;
        }
    }

    return false;
}

//Cadastra cidades
void cadastrarCidade() {

    Cidade novaCidade;
    bool nomeCorreto = false;

    // o codigo nao pode ser negativo (-1 significa "nenhuma cidade")
    novaCidade.codigo = lerInteiro("Codigo da cidade: ", 0);

    if (!fimDaEntrada) {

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

                cidades.push_back(novaCidade);

                cout << "Cidade cadastrada com sucesso!" << endl;
            }
        }
    }
}

//Cadastra estrada
void cadastrarEstrada() {

    int cidade1 = lerInteiro("Codigo da primeira cidade: ", 0);
    int cidade2 = lerInteiro("Codigo da segunda cidade: ", 0);

    list<Cidade>::iterator primeira = procurarCidade(cidade1);
    list<Cidade>::iterator segunda = procurarCidade(cidade2);

    if (fimDaEntrada) {

        // a entrada acabou: nao cadastra nada

    } else if (primeira == cidades.end() || segunda == cidades.end()) {

        cout << "Uma das cidades nao foi encontrada." << endl;

    } else if (cidade1 == cidade2) {

        cout << "Nao e possivel cadastrar estrada para a mesma cidade." << endl;

    } else if (estradaExiste(cidade1, cidade2)) {

        cout << "Essa estrada ja esta cadastrada." << endl;

    } else {

        double distancia;

        if (lerDistancia("Distancia da estrada: ", distancia)) {

            // grafo nao direcionado: grava A -> B e B -> A
            Estrada novaEstrada;

            novaEstrada.destino = cidade2;
            novaEstrada.distancia = distancia;

            primeira->adjacentes.push_back(novaEstrada);   // push_back COPIA a estrada

            novaEstrada.destino = cidade1;

            segunda->adjacentes.push_back(novaEstrada);

            cout << "Estrada cadastrada com sucesso!" << endl;
        }
    }
}

// Procura o Caminho de uma cidade na lista auxiliar do Dijkstra
list<Caminho>::iterator procurarCaminho(list<Caminho> &caminhos, int codigo) {

    list<Caminho>::iterator it;

    for (it = caminhos.begin(); it != caminhos.end(); it++) {

        if (it->codigo == codigo) {
            return it;
        }
    }

    return caminhos.end();
}

// Devolve o codigo do Centro Pokemon mais proximo de inicio
int dijkstra(int inicio, list<Caminho> &caminhos) {

    int atual;
    int menorCodigo;              // cidade nao visitada com menor distancia
    double menorDistancia = 0;
    int centro = -1;              // -1 = nenhum centro encontrado ainda

    // preparacao: um Caminho para cada cidade
    list<Cidade>::iterator c;

    for (c = cidades.begin(); c != cidades.end(); c++) {

        Caminho novo;

        novo.codigo = c->codigo;
        novo.distancia = NAO_ALCANCADA;
        novo.anterior = -1;
        novo.visitado = false;

        caminhos.push_back(novo);
    }

    // a cidade de partida esta a distancia zero dela mesma
    procurarCaminho(caminhos, inicio)->distancia = 0;

    while (true) {

        menorCodigo = -1;

        list<Caminho>::iterator it;

        // Cidades nao alcancadas (distancia negativa) nunca sao escolhidas.
        for (it = caminhos.begin(); it != caminhos.end(); it++) {

            if (!it->visitado && it->distancia >= 0) {

                if (menorCodigo == -1 || it->distancia < menorDistancia) {

                    menorDistancia = it->distancia;
                    menorCodigo = it->codigo;
                }
            }
        }

        // Nao sobrou cidade alcancavel: termina a busca
        if (menorCodigo == -1) {
            break;
        }

        atual = menorCodigo;

        list<Caminho>::iterator caminhoAtual = procurarCaminho(caminhos, atual);

        caminhoAtual->visitado = true;

        list<Cidade>::iterator cidadeAtual = procurarCidade(atual);

        // a primeira cidade com centro a ser visitada e a mais proxima
        if (cidadeAtual->centroPokemon && atual != inicio) {

            centro = atual;

            break;
        }

        list<Estrada>::iterator e;

        for (e = cidadeAtual->adjacentes.begin();
             e != cidadeAtual->adjacentes.end(); e++) {

            list<Caminho>::iterator vizinho =
                procurarCaminho(caminhos, e->destino);

            double novaDistancia =
                caminhoAtual->distancia + e->distancia;

            // vizinho ainda nao alcancado ou caminho novo mais curto
            if (!vizinho->visitado &&
                (vizinho->distancia < 0 ||
                 novaDistancia < vizinho->distancia)) {

                vizinho->distancia = novaDistancia;
                vizinho->anterior = atual;
            }
        }
    }

    return centro;
}

// Monta a rota de tras para frente, seguindo o campo anterior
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

        list<int>::iterator proximo = r;
        proximo++;

        if (proximo != rota.end()) {
            cout << " -> ";
        }
    }

    cout << endl;
}

// Devolve a distancia da estrada entre as cidades a e b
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

// Desenha o caminho no terminal, uma cidade embaixo da outra, com a distancia de cada estrada entre elas.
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

//Arvore binaria de busca
No* buscarPorNome(No *raiz, string nome) {

    if (raiz == NULL || minusculas(raiz->pokemon.nome) == minusculas(nome)) {
        return raiz;
    }

    if (minusculas(nome) < minusculas(raiz->pokemon.nome)) {
        return buscarPorNome(raiz->esquerda, nome);
    }

    return buscarPorNome(raiz->direita, nome);
}

// Procura o pokemon que usa esse numero (ou NULL).
No* buscarPorNumero(No *raiz, int numero) {

    if (raiz == NULL) {
        return NULL;
    }

    if (raiz->pokemon.numero == numero) {
        return raiz;
    }

    No *achado = buscarPorNumero(raiz->esquerda, numero);

    if (achado == NULL) {
        achado = buscarPorNumero(raiz->direita, numero);
    }

    return achado;
}

// Maior numero cadastrado (usado para sugerir o proximo numero livre)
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

// Insere por nome. Retorna a raiz da subarvore
No* inserirPorNome(No *raiz, Pokemon pokemon) {

    if (raiz == NULL) {

        No *novo = new No;

        novo->pokemon = pokemon;
        novo->esquerda = NULL;
        novo->direita = NULL;

        return novo;
    }

    string nome = minusculas(pokemon.nome);
    string nomeRaiz = minusculas(raiz->pokemon.nome);

    if (nome < nomeRaiz) {

        raiz->esquerda = inserirPorNome(raiz->esquerda, pokemon);

    } else if (nome > nomeRaiz) {

        raiz->direita = inserirPorNome(raiz->direita, pokemon);
    }

    // nome igual: nao insere repetido
    return raiz;
}

// Remove o pokemon com esse nome e devolve a nova raiz da subarvore
No* removerPorNome(No *raiz, string nome, bool &removido) {

    if (raiz == NULL) {
        return NULL;
    }

    string chave = minusculas(nome);
    string chaveRaiz = minusculas(raiz->pokemon.nome);

    if (chave < chaveRaiz) {

        raiz->esquerda = removerPorNome(raiz->esquerda, nome, removido);

    } else if (chave > chaveRaiz) {

        raiz->direita = removerPorNome(raiz->direita, nome, removido);

    } else {

        removido = true;

        // caso 1 (folha) e caso 2 (so filho a direita)
        if (raiz->esquerda == NULL) {

            No *filho = raiz->direita;
            delete raiz;

            return filho;
        }

        // caso 2: so filho a esquerda
        if (raiz->direita == NULL) {

            No *filho = raiz->esquerda;
            delete raiz;

            return filho;
        }

        // caso 3: dois filhos. O sucessor e o menor nome da subarvore direita
        No *sucessor = raiz->direita;

        while (sucessor->esquerda != NULL) {
            sucessor = sucessor->esquerda;
        }

        // copia o sucessor para este no e remove o sucessor da direita
        raiz->pokemon = sucessor->pokemon;
        raiz->direita = removerPorNome(raiz->direita, sucessor->pokemon.nome, removido);
    }

    return raiz;
}

// Percurso em ordem (esquerda, no, direita): ordem alfabetica crescente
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

// Libera todos os nos (pos-ordem: filhos apagados antes do pai)
void liberarArvore(No *raiz) {

    if (raiz != NULL) {

        liberarArvore(raiz->esquerda);
        liberarArvore(raiz->direita);

        delete raiz;
    }
}

//Cadastra Pokemon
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

        if (!fimDaEntrada) {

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

        raizNome = inserirPorNome(raizNome, novoPokemon);

        cout << "Pokemon cadastrado com sucesso!" << endl;
    }
}

//Remove Pokemon
void removerPokemon() {

    bool removido = false;

    string nome = lerLinha("Nome do Pokemon: ");

    if (!fimDaEntrada) {

        raizNome = removerPorNome(raizNome, nome, removido);

        if (removido) {

            cout << "Pokemon removido com sucesso!" << endl;

        } else {

            cout << "Pokemon nao encontrado." << endl;
        }
    }
}

//Ordem alfabetica de nome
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

//Ordem alfabetica de tipo
bool vemAntesPorTipo(Pokemon a, Pokemon b) {

    string tipoA = minusculas(a.tipo);
    string tipoB = minusculas(b.tipo);

    if (tipoA != tipoB) {
        return tipoA < tipoB;
    }

    return minusculas(a.nome) < minusculas(b.nome);
}

No* inserirPorTipo(No *raiz, Pokemon pokemon) {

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

// Percorre a arvore por nome e insere uma copia de cada pokemon na arvore
No* copiarParaArvoreTipo(No *origem, No *raizTipo) {

    if (origem != NULL) {

        raizTipo = inserirPorTipo(raizTipo, origem->pokemon);
        raizTipo = copiarParaArvoreTipo(origem->esquerda, raizTipo);
        raizTipo = copiarParaArvoreTipo(origem->direita, raizTipo);
    }

    return raizTipo;
}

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

        // a arvore por tipo era so para a listagem: libera a memoria
        liberarArvore(raizTipo);
    }
}

// Percorre a arvore (ordenada por nome) contando o tipo procurado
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

// O tipo e padronizado como no cadastro: "fogo" e "FOGO" contam como "Fogo"
void contarPokemonsPorTipo() {

    if (raizNome == NULL) {

        cout << "Nenhum Pokemon cadastrado." << endl;

    } else {

        string tipo = padronizarNome(lerLinha("Tipo do Pokemon: "));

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

// Raio da busca em metros (1 unidade do mapa = 1 metro)
const int RAIO_BUSCA = 100;

// Diz se o pokemon esta a ate RAIO_BUSCA metros da posicao (x, y).
bool estaNoRaio(Pokemon pokemon, int x, int y) {

    double dx = (double)pokemon.x - x;
    double dy = (double)pokemon.y - y;

    return dx * dx + dy * dy <= (double)RAIO_BUSCA * RAIO_BUSCA;
}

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

// Percurso em ordem: os pokemons do raio saem em ordem alfabetica de nome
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

// Pede a localizacao atual da Pokedex (coordenadas podem ser negativas)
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

//Menu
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

        string opcao = minusculas(lerLinha("Escolha uma opcao: ")); // aceita letras minusculas e maiusculas

        if (opcao.length() != 1) {
            opcao = "?";   // vazio ou mais de uma letra: cai no "default"
        }

        if (!fimDaEntrada) {

            if (opcao[0] == 'a') {
                cadastrarCidade();

            } else if (opcao[0] == 'b') {
                cadastrarEstrada();

            } else if (opcao[0] == 'c') {
                buscarCentroPokemon();

            } else if (opcao[0] == 'd') {
                cadastrarPokemon();

            } else if (opcao[0] == 'e') {
                removerPokemon();

            } else if (opcao[0] == 'f') {
                listarPokemonsPorNome();

            } else if (opcao[0] == 'g') {
                listarPokemonsPorTipo();

            } else if (opcao[0] == 'h') {
                contarPokemonsPorTipo();

            } else if (opcao[0] == 'i') {
                encontrarPokemonsProximos();

            } else if (opcao[0] == 's') {
                cout << "Encerrando a Pokedex..." << endl;
                sair = true;

            } else {
                cout << "Opcao invalida!" << endl;
            }
        }
    }

    if (fimDaEntrada) {
        cout << endl << "Fim da entrada. Encerrando a Pokedex..." << endl;
    }
}

int main() {

    // mostra ate 15 algarismos nas distancias
    cout << setprecision(15);

    menu();

    // libera a memoria dos Pokemons
    liberarArvore(raizNome);
    raizNome = NULL;

    return 0;
}
