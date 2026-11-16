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
//
// Projeto: Pokédex
// ==========================================

#include <iostream>
#include <list>
#include <string>
using namespace std;

// ESTRUTURAS DO PROJETO
// O grafo representa as cidades e as estradas que ligam uma cidade a outra.
// Cada cidade funciona como um vertice e cada estrada como uma aresta com distancia (peso).
struct Estrada {
    int destino;
    double distancia;
};

// Guarda as informacoes de uma cidade e a lista de estradas que saem dela.
struct Cidade {
    int codigo;
    string nome;
    bool centroPokemon;
    list<Estrada> adjacentes;
};

// Estrutura temporaria utilizada pelo algoritmo de Dijkstra.
// Guarda a menor distancia conhecida, a cidade anterior e se o caminho ja foi visitado.
struct Caminho {
    int codigo;
    double distancia;
    int anterior;
    bool visitado;
};

// Armazena todos os dados de um Pokemon cadastrado na Pokedex.
struct Pokemon {
    string nome;
    string tipo;
    int numero;
    int x;
    int y;
};

// Cada no da arvore guarda um Pokemon e aponta para os filhos esquerdo e direito.
// A arvore e organizada pelo nome do Pokemon, em ordem alfabetica.
struct No {
    Pokemon pokemon;
    No *esquerda;
    No *direita;
};

// Limite aceito para a distancia de uma estrada.
const double DISTANCIA_MAXIMA = 1000000;   // o Dijkstra usa 1e9 como "infinito"

// Lista global que armazena todas as cidades cadastradas.
list<Cidade> cidades;

// Ponteiro para o primeiro no da arvore de Pokemons.
// NULL indica que ainda nao ha nenhum Pokemon cadastrado.
No *raizNome = NULL;

// Procura uma cidade pelo codigo.
// Retorna o iterador da cidade encontrada ou cidades.end() se nao existir.
list<Cidade>::iterator procurarCidade(int codigo) {

    list<Cidade>::iterator it;

    // Percorre todas as cidades cadastradas ate encontrar o codigo procurado.
    for (it = cidades.begin(); it != cidades.end(); it++) {

        if (it->codigo == codigo) {
            return it;
        }
    }

    return cidades.end();
}

// Verifica se o caractere representa uma letra.
// A verificacao tambem aceita bytes de caracteres acentuados em UTF-8.
bool eLetra(char c) {

    // unsigned char: letras acentuadas ocupam bytes de 128 a 255, que em char
    // (com sinal) viram numeros negativos e falhariam na comparacao
    unsigned char u = c;

    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || u >= 128;
}

// Identifica os principais caracteres considerados espacos em branco.
bool eEspaco(char c) {

    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

// Nome de cidade ou de Pokemon: letras, numeros, espaco, - ' e .
// Precisa ter pelo menos uma letra
// Valida nomes de cidades e de Pokemons.
// Permite letras, numeros, espacos e alguns sinais de pontuacao.
// Exige que exista pelo menos uma letra no nome.
bool nomeValido(string nome) {

    bool temLetra = false;
    size_t i;

    for (i = 0; i < nome.length(); i++) {

        char c = nome[i];

        if (eLetra(c)) {

            temLetra = true;

        } else if (!((c >= '0' && c <= '9') || c == ' ' || c == '-' ||
                     c == '\'' || c == '.')) {

            return false;
        }
    }

    return temLetra;
}

// Tipo do Pokemon: somente letras e espaco (nada de numeros ou simbolos)
// Valida o tipo do Pokemon: aceita somente letras e espacos.
// Tambem exige pelo menos uma letra.
bool tipoValido(string tipo) {

    bool temLetra = false;
    size_t i;

    for (i = 0; i < tipo.length(); i++) {

        if (eLetra(tipo[i])) {

            temLetra = true;

        } else if (tipo[i] != ' ') {

            return false;
        }
    }

    return temLetra;
}

// Tira espacos do comeco e do fim e deixa so um espaco entre as palavras
// Padroniza os espacos de um texto: remove espacos do inicio e do fim
// e substitui sequencias de varios espacos por apenas um.
string limparEspacos(string texto) {

    string resultado = "";
    bool espacoPendente = false;
    size_t i;

    // Analisa cada caractere para montar a versao sem espacos excedentes.
    for (i = 0; i < texto.length(); i++) {

        if (eEspaco(texto[i])) {

            espacoPendente = true;

        } else {

            if (espacoPendente && !resultado.empty()) {
                resultado += ' ';
            }

            espacoPendente = false;
            resultado += texto[i];
        }
    }

    return resultado;
}

// Converte letras minusculas do alfabeto ingles para maiusculas.
// Outros caracteres, inclusive acentuados, permanecem como estao.
char maiuscula(char c) {

    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 'A';
    }

    return c;
}

// Converte letras maiusculas do alfabeto ingles para minusculas.
char minuscula(char c) {

    if (c >= 'A' && c <= 'Z') {
        return c - 'A' + 'a';
    }

    return c;
}

// Limpa os espacos e deixa cada palavra com a primeira letra maiuscula
// Ex: "  pIKAchu " -> "Pikachu"
string padronizarNome(string texto) {

    string resultado = limparEspacos(texto);
    bool inicioDePalavra = true;
    size_t i;

    for (i = 0; i < resultado.length(); i++) {

        if (resultado[i] == ' ') {

            inicioDePalavra = true;

        } else {

            if (inicioDePalavra) {
                resultado[i] = maiuscula(resultado[i]);
            } else {
                resultado[i] = minuscula(resultado[i]);
            }

            inicioDePalavra = false;
        }
    }

    return resultado;
}

// Compara sem diferenciar maiusculas de minusculas ("recife" = "Recife")
// Verifica se ja existe uma cidade com o mesmo nome.
// A comparacao padroniza os nomes antes de comparar, evitando diferencas
// causadas apenas por maiusculas, minusculas ou espacos extras.
bool nomeExiste(string nome) {

    list<Cidade>::iterator it;

    for (it = cidades.begin(); it != cidades.end(); it++) {

        if (padronizarNome(it->nome) == padronizarNome(nome)) {
            return true;
        }
    }

    return false;
}

// Verifica se ja existe uma estrada ligando as duas cidades informadas.
// A busca e feita na lista de adjacencias da primeira cidade.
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

// Le uma linha do teclado. Se a entrada acabar (Ctrl+D / Ctrl+Z), lanca um
// aviso que e tratado no main; sem isso os lacos "digite de novo" nunca terminariam
// Le uma linha completa, permitindo entradas com espacos.
// Se nao for possivel ler (fim da entrada), interrompe o fluxo com uma excecao.
void lerLinha(string &linha) {

    if (!getline(cin, linha)) {
        throw 0;
    }
}

// Le uma linha inteira e so aceita se for um numero inteiro completo
// ("12abc", "5.7" e "abc" sao recusados)
// Le e valida um numero inteiro digitado pelo usuario.
// A funcao recusa letras, casas decimais e valores fora do limite previsto.
// O resultado e armazenado em valor; retorna true se a leitura for valida.
bool lerInteiro(string mensagem, int &valor) {

    string linha;
    long long numero = 0;
    bool negativo = false;
    size_t i = 0;

    cout << mensagem;
    lerLinha(linha);

    linha = limparEspacos(linha);

    if (!linha.empty() && (linha[0] == '-' || linha[0] == '+')) {

        negativo = (linha[0] == '-');
        i = 1;
    }

    if (i >= linha.length()) {

        cout << "Entrada invalida! Digite um numero inteiro." << endl;

        return false;
    }

    for (; i < linha.length(); i++) {

        if (linha[i] < '0' || linha[i] > '9') {

            cout << "Entrada invalida! Digite um numero inteiro." << endl;

            return false;
        }

        numero = numero * 10 + (linha[i] - '0');

        if (numero > 2000000000LL) {

            cout << "Numero muito grande!" << endl;

            return false;
        }
    }

    if (negativo) {
        numero = -numero;
    }

    valor = (int)numero;

    return true;
}

// Le uma distancia: aceita ponto ou virgula como separador decimal (12.5 ou 12,5)
// Le uma distancia positiva, aceitando ponto ou virgula como separador decimal.
// Exemplo: 12.5 ou 12,5. A funcao rejeita letras e valores iguais a zero.
bool lerDistancia(string mensagem, double &valor) {

    string linha;
    double inteira = 0;
    double fracao = 0;
    double escala = 1;
    bool temSeparador = false;
    bool temDigito = false;
    size_t i;

    cout << mensagem;
    lerLinha(linha);

    linha = limparEspacos(linha);

    for (i = 0; i < linha.length(); i++) {

        char c = linha[i];

        if (c >= '0' && c <= '9') {

            temDigito = true;

            if (!temSeparador) {

                inteira = inteira * 10 + (c - '0');

            } else if (escala < 1000000) {

                escala = escala * 10;
                fracao = fracao * 10 + (c - '0');
            }

            if (inteira > DISTANCIA_MAXIMA) {

                cout << "Distancia muito grande! O maximo e "
                     << (int)DISTANCIA_MAXIMA << "." << endl;

                return false;
            }

        } else if ((c == '.' || c == ',') && !temSeparador) {

            temSeparador = true;

        } else {

            cout << "Distancia invalida! Digite um numero positivo (ex: 12.5)." << endl;

            return false;
        }
    }

    if (!temDigito) {

        cout << "Distancia invalida! Digite um numero positivo (ex: 12.5)." << endl;

        return false;
    }

    valor = inteira + fracao / escala;

    if (valor <= 0) {

        cout << "A distancia deve ser maior que zero." << endl;

        return false;
    }

    if (valor > DISTANCIA_MAXIMA) {

        cout << "Distancia muito grande! O maximo e "
             << (int)DISTANCIA_MAXIMA << "." << endl;

        return false;
    }

    return true;
}

// Le uma coordenada do mapa (inteiro maior ou igual a zero)
// Le uma coordenada inteira e garante que ela seja maior ou igual a zero.
bool lerCoordenada(string mensagem, int &valor) {

    if (!lerInteiro(mensagem, valor)) {
        return false;
    }

    if (valor < 0) {

        cout << "A coordenada deve ser maior ou igual a zero." << endl;

        return false;
    }

    return true;
}

// CADASTRO DE CIDADES
// Solicita codigo, nome e informacao sobre a existencia de Centro Pokemon.
// Antes de inserir, verifica se o codigo e o nome ja estao cadastrados.
void cadastrarCidade() {

    Cidade novaCidade;
    string resposta;
    bool nomeCorreto = false;

    if (!lerInteiro("Codigo da cidade: ", novaCidade.codigo)) {
        return;
    }

    // -1 e usado pelo Dijkstra como "nenhuma cidade"
    if (novaCidade.codigo < 0) {

        cout << "O codigo deve ser maior ou igual a zero." << endl;

        return;
    }

    if (procurarCidade(novaCidade.codigo) != cidades.end()) {

        cout << "Esse codigo ja esta cadastrado." << endl;

        return;
    }

    while (!nomeCorreto) {

        cout << "Nome da cidade: ";
        lerLinha(novaCidade.nome);

        novaCidade.nome = limparEspacos(novaCidade.nome);

        if (!nomeValido(novaCidade.nome)) {

            cout << "Nome invalido! Digite um nome com letras "
                 << "(tambem sao aceitos numeros, espaco, - ' e .)." << endl;

        } else if (nomeExiste(novaCidade.nome)) {

            cout << "Essa cidade ja esta cadastrada." << endl;

        } else {

            nomeCorreto = true;
        }
    }

    while (true) {

        cout << "Existe Centro Pokemon? (s/n): ";
        lerLinha(resposta);

        resposta = limparEspacos(resposta);

        if (resposta == "s" || resposta == "S") {

            novaCidade.centroPokemon = true;
            break;

        } else if (resposta == "n" || resposta == "N") {

            novaCidade.centroPokemon = false;
            break;

        } else {

            cout << "Opcao invalida! Digite s ou n." << endl;
        }
    }

    cidades.push_back(novaCidade);

    cout << "Cidade cadastrada com sucesso!" << endl;
}

// CADASTRO DE ESTRADAS
// Recebe duas cidades ja cadastradas e a distancia entre elas.
// A estrada e adicionada nas duas listas de adjacencia, pois o caminho
// pode ser percorrido nos dois sentidos.
void cadastrarEstrada() {

    int cidade1;
    int cidade2;
    double distancia;

    if (!lerInteiro("Codigo da primeira cidade: ", cidade1)) {
        return;
    }

    if (!lerInteiro("Codigo da segunda cidade: ", cidade2)) {
        return;
    }

    list<Cidade>::iterator primeira = procurarCidade(cidade1);
    list<Cidade>::iterator segunda = procurarCidade(cidade2);

    if (primeira == cidades.end() || segunda == cidades.end()) {

        cout << "Uma das cidades nao foi encontrada." << endl;

        return;
    }

    if (cidade1 == cidade2) {

        cout << "Nao e possivel cadastrar estrada para a mesma cidade." << endl;

        return;
    }

    if (estradaExiste(cidade1, cidade2)) {

        cout << "Essa estrada ja esta cadastrada." << endl;

        return;
    }

    if (!lerDistancia("Distancia da estrada: ", distancia)) {
        return;
    }

    // Como o grafo e nao direcionado, registra a mesma estrada nas duas cidades.
    Estrada novaEstrada;

    novaEstrada.destino = cidade2;
    novaEstrada.distancia = distancia;

    primeira->adjacentes.push_back(novaEstrada);

    novaEstrada.destino = cidade1;

    segunda->adjacentes.push_back(novaEstrada);

    cout << "Estrada cadastrada com sucesso!" << endl;
}

// Procura, na lista auxiliar do Dijkstra, o caminho correspondente ao codigo.
list<Caminho>::iterator procurarCaminho(list<Caminho> &caminhos, int codigo) {

    list<Caminho>::iterator it;

    for (it = caminhos.begin(); it != caminhos.end(); it++) {

        if (it->codigo == codigo) {
            return it;
        }
    }

    return caminhos.end();
}

// BUSCA DO CENTRO POKEMON MAIS PROXIMO
// Utiliza o algoritmo de Dijkstra para encontrar o Centro Pokemon
// com a menor distancia a partir da cidade informada.
void buscarCentroPokemon() {

    int inicio;
    int atual;
    int menorCodigo;
    double menorDistancia;

    if (!lerInteiro("Codigo da cidade atual: ", inicio)) {
        return;
    }

    list<Cidade>::iterator cidadeInicial = procurarCidade(inicio);

    if (cidadeInicial == cidades.end()) {

        cout << "Cidade nao encontrada." << endl;

        return;
    }

    list<Caminho> caminhos;

    list<Cidade>::iterator c;

    // Inicialmente, todas as cidades recebem distancia infinita,
    // nenhuma cidade anterior e estado de nao visitada.
    for (c = cidades.begin(); c != cidades.end(); c++) {

        Caminho novo;

        novo.codigo = c->codigo;
        novo.distancia = 1000000000.0;
        novo.anterior = -1;
        novo.visitado = false;

        caminhos.push_back(novo);
    }

    list<Caminho>::iterator inicial = procurarCaminho(caminhos, inicio);

    inicial->distancia = 0;

    int centro = -1;

    // A cada repeticao, escolhe a cidade nao visitada com menor distancia.
    while (true) {

        menorDistancia = 1000000000.0;
        menorCodigo = -1;

        list<Caminho>::iterator it;

        for (it = caminhos.begin(); it != caminhos.end(); it++) {

            if (!it->visitado && it->distancia < menorDistancia) {

                menorDistancia = it->distancia;
                menorCodigo = it->codigo;
            }
        }

        if (menorCodigo == -1) {
            break;
        }

        atual = menorCodigo;

        list<Caminho>::iterator caminhoAtual = procurarCaminho(caminhos, atual);

        caminhoAtual->visitado = true;

        list<Cidade>::iterator cidadeAtual = procurarCidade(atual);

        if (cidadeAtual->centroPokemon && atual != inicio) {

            centro = atual;

            break;
        }

        list<Estrada>::iterator e;

        // Atualiza as distancias das cidades vizinhas (relaxamento das arestas).
        for (e = cidadeAtual->adjacentes.begin();
             e != cidadeAtual->adjacentes.end(); e++) {

            list<Caminho>::iterator vizinho =
                procurarCaminho(caminhos, e->destino);

            double novaDistancia =
                caminhoAtual->distancia + e->distancia;

            if (!vizinho->visitado &&
                novaDistancia < vizinho->distancia) {

                vizinho->distancia = novaDistancia;
                vizinho->anterior = atual;
            }
        }
    }

    if (centro == -1) {

        cout << "Nenhum Centro Pokemon encontrado." << endl;

    } else {

        cout << "Centro Pokemon encontrado na cidade " << centro << endl;

        list<int> rota;

        atual = centro;

        while (atual != inicio) {

            rota.push_front(atual);

            list<Caminho>::iterator caminhoAtual =
                procurarCaminho(caminhos, atual);

            atual = caminhoAtual->anterior;
        }

        rota.push_front(inicio);

        list<Caminho>::iterator caminhoCentro =
            procurarCaminho(caminhos, centro);

        cout << "Distancia total: " << caminhoCentro->distancia << endl;

        cout << "Rota: ";

        list<int>::iterator r;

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
}

// Busca um Pokemon pelo nome na arvore binaria.
// Como a arvore esta ordenada pelo nome, escolhe apenas um dos lados
// a cada comparacao, ate encontrar o Pokemon ou chegar a um ponteiro NULL.
No* buscarPorNome(No *raiz, string nome) {

    if (raiz == NULL || raiz->pokemon.nome == nome) {
        return raiz;
    }

    if (nome < raiz->pokemon.nome) {
        return buscarPorNome(raiz->esquerda, nome);
    }

    return buscarPorNome(raiz->direita, nome);
}

// A arvore e ordenada por nome, entao buscar por numero percorre todos os nos
// Busca um Pokemon pelo numero.
// Como a arvore esta organizada pelo nome, nao e possivel decidir
// somente pelo numero qual lado seguir; por isso percorre os nos.
No* buscarPorNumero(No *raiz, int numero) {

    if (raiz == NULL) {
        return NULL;
    }

    if (raiz->pokemon.numero == numero) {
        return raiz;
    }

    No *achado = buscarPorNumero(raiz->esquerda, numero);

    if (achado != NULL) {
        return achado;
    }

    return buscarPorNumero(raiz->direita, numero);
}

// Percorre a arvore e retorna o maior numero de Pokemon cadastrado.
// E usado para informar uma sugestao de proximo numero livre.
int maiorNumero(No *raiz) {

    if (raiz == NULL) {
        return 0;
    }

    int maior = raiz->pokemon.numero;
    int e = maiorNumero(raiz->esquerda);
    int d = maiorNumero(raiz->direita);

    if (e > maior) {
        maior = e;
    }

    if (d > maior) {
        maior = d;
    }

    return maior;
}

// Insere na arvore e devolve a raiz da subarvore (nome repetido nao e inserido)
// INSERCAO NA ARVORE
// Insere o Pokemon na posicao correta conforme a ordem alfabetica do nome.
// Retorna a raiz atualizada da subarvore.
No* inserirPorNome(No *raiz, Pokemon pokemon) {

    if (raiz == NULL) {

        No *novo = new No;

        novo->pokemon = pokemon;
        novo->esquerda = NULL;
        novo->direita = NULL;

        return novo;
    }

    if (pokemon.nome < raiz->pokemon.nome) {

        raiz->esquerda = inserirPorNome(raiz->esquerda, pokemon);

    } else if (pokemon.nome > raiz->pokemon.nome) {

        raiz->direita = inserirPorNome(raiz->direita, pokemon);
    }

    return raiz;
}

// Remove pelo nome e devolve a nova raiz da subarvore
// "removido" informa se o pokemon existia
// REMOCAO NA ARVORE
// Localiza o Pokemon pelo nome e remove o no correspondente.
// Existem tres situacoes: no sem filhos, com um filho ou com dois filhos.
// No caso de dois filhos, substitui o valor pelo sucessor da subarvore direita.
No* removerPorNome(No *raiz, string nome, bool &removido) {

    if (raiz == NULL) {
        return NULL;
    }

    if (nome < raiz->pokemon.nome) {

        raiz->esquerda = removerPorNome(raiz->esquerda, nome, removido);

    } else if (nome > raiz->pokemon.nome) {

        raiz->direita = removerPorNome(raiz->direita, nome, removido);

    } else {

        removido = true;

        // Caso 1: o no nao possui filho esquerdo; o filho direito assume seu lugar.
        if (raiz->esquerda == NULL) {

            No *filho = raiz->direita;
            delete raiz;

            return filho;
        }

        // Caso 2: o no nao possui filho direito; o filho esquerdo assume seu lugar.
        if (raiz->direita == NULL) {

            No *filho = raiz->esquerda;
            delete raiz;

            return filho;
        }

        // dois filhos: usa o sucessor (menor nome da subarvore direita)
        No *sucessor = raiz->direita;

        while (sucessor->esquerda != NULL) {
            sucessor = sucessor->esquerda;
        }

        // Copia os dados do sucessor para o no que sera mantido.
        raiz->pokemon = sucessor->pokemon;
        raiz->direita = removerPorNome(raiz->direita, sucessor->pokemon.nome, removido);
    }

    return raiz;
}

// Percurso em ordem (esquerda, no, direita): imprime em ordem crescente de nome
// LISTAGEM EM ORDEM ALFABETICA
// Percorre a arvore na ordem esquerda, raiz e direita.
// Como a arvore e organizada pelo nome, os Pokemons aparecem em ordem alfabetica.
// O contador registra quantos Pokemons foram exibidos.
void imprimirEmOrdem(No *raiz, int &contador) {

    if (raiz == NULL) {
        return;
    }

    imprimirEmOrdem(raiz->esquerda, contador);

    cout << "N. " << raiz->pokemon.numero
         << " | Nome: " << raiz->pokemon.nome
         << " | Tipo: " << raiz->pokemon.tipo
         << " | Local: (" << raiz->pokemon.x
         << ", " << raiz->pokemon.y << ")" << endl;

    contador++;

    imprimirEmOrdem(raiz->direita, contador);
}

// CADASTRO DE POKEMON
// Solicita nome, tipo, numero e coordenadas.
// Verifica se o nome e o numero ja estao sendo utilizados antes de inserir.
void cadastrarPokemon() {

    Pokemon novoPokemon;
    bool nomeCorreto = false;

    while (!nomeCorreto) {

        cout << "Nome do Pokemon: ";
        lerLinha(novoPokemon.nome);

        novoPokemon.nome = padronizarNome(novoPokemon.nome);

        if (!nomeValido(novoPokemon.nome)) {

            cout << "Nome invalido! Digite um nome com letras "
                 << "(tambem sao aceitos numeros, espaco, - ' e .)." << endl;

        } else if (buscarPorNome(raizNome, novoPokemon.nome) != NULL) {

            cout << "Esse Pokemon ja esta cadastrado." << endl;

        } else {

            nomeCorreto = true;
        }
    }

    while (true) {

        cout << "Tipo do Pokemon: ";
        lerLinha(novoPokemon.tipo);

        novoPokemon.tipo = padronizarNome(novoPokemon.tipo);

        if (tipoValido(novoPokemon.tipo)) {
            break;
        }

        cout << "Tipo invalido! Digite apenas letras (sem numeros ou simbolos)." << endl;
    }

    while (true) {

        if (!lerInteiro("Numero do Pokemon: ", novoPokemon.numero)) {
            continue;
        }

        if (novoPokemon.numero <= 0) {

            cout << "O numero deve ser maior que zero." << endl;

        } else {

            No *dono = buscarPorNumero(raizNome, novoPokemon.numero);

            if (dono != NULL) {

                cout << "Esse numero ja pertence a " << dono->pokemon.nome
                     << ". Proximo numero livre: "
                     << maiorNumero(raizNome) + 1 << endl;

            } else {

                break;
            }
        }
    }

    while (!lerCoordenada("Coordenada x: ", novoPokemon.x)) {
    }

    while (!lerCoordenada("Coordenada y: ", novoPokemon.y)) {
    }

    raizNome = inserirPorNome(raizNome, novoPokemon);

    cout << "Pokemon cadastrado com sucesso!" << endl;
}

// REMOVE um Pokemon da Pokedex usando seu nome.
// Primeiro verifica se a arvore esta vazia e depois informa se a remocao ocorreu.
void removerPokemon() {

    string nome;
    bool removido = false;

    if (raizNome == NULL) {

        cout << "Lista vazia." << endl;

        return;
    }

    cout << "Nome do Pokemon: ";
    lerLinha(nome);

    nome = padronizarNome(nome);

    raizNome = removerPorNome(raizNome, nome, removido);

    if (removido) {

        cout << "Pokemon removido com sucesso!" << endl;

    } else {

        cout << "Pokemon nao encontrado." << endl;
    }
}

// Exibe todos os Pokemons em ordem alfabetica de nome.
// Tambem apresenta a quantidade total de registros.
void listarPokemonsPorNome() {

    if (raizNome == NULL) {

        cout << "Pokedex sem registros." << endl;

        return;
    }

    int contador = 0;

    imprimirEmOrdem(raizNome, contador);

    cout << "Total: " << contador << " Pokemons." << endl;
}

// Opcao reservada para a listagem alfabetica por tipo.
// A funcionalidade ainda nao foi implementada.
void listarPokemonsPorTipo() {

    cout << "Funcionalidade em construcao" << endl;
}

// Opcao reservada para contar quantos Pokemons existem de cada tipo.
// A funcionalidade ainda nao foi implementada.
void contarPokemonsPorTipo() {

    cout << "Funcionalidade em construcao" << endl;
}

// Opcao reservada para localizar Pokemons proximos no mapa.
// A funcionalidade ainda nao foi implementada.
void encontrarPokemonsProximos() {

    cout << "Funcionalidade em construcao" << endl;
}

// MENU PRINCIPAL
// Mostra as opcoes disponiveis e chama a funcao correspondente
// de acordo com a letra digitada pelo usuario. O menu se repete ate escolher S.
void menu() {

    string linha;
    char opcao;

    while (true) {

        cout << endl;
        cout << "================== POKEDEX ====================" << endl;
        cout << "a. Cadastrar cidade" << endl;
        cout << "b. Cadastrar estrada" << endl;
        cout << "c. Buscar centro Pokemon mais proximo" << endl;
        cout << "d. Cadastrar Pokemon" << endl;
        cout << "e. Remover Pokemon" << endl;
        cout << "f. Listar Pokemons (ordem alfabetica de nome)" << endl;
        cout << "g. Listar Pokemons (ordem alfabetica de tipo)" << endl;
        cout << "h. Contar Pokemons de cada tipo" << endl;
        cout << "i. Encontrar Pokemons proximos" << endl;
        cout << "s. Sair" << endl;
        cout << "===============================================" << endl;

        cout << "Escolha uma opcao: ";

        lerLinha(linha);

        linha = limparEspacos(linha);

        // so vale se for exatamente uma letra ("abc" nao vira "a")
        opcao = ' ';

        // Aceita somente uma letra por vez como opcao do menu.
        if (linha.length() == 1) {
            opcao = linha[0];
        }

        if (opcao == 'a' || opcao == 'A') {

            cadastrarCidade();

        } else if (opcao == 'b' || opcao == 'B') {

            cadastrarEstrada();

        } else if (opcao == 'c' || opcao == 'C') {

            buscarCentroPokemon();

        } else if (opcao == 'd' || opcao == 'D') {

            cadastrarPokemon();

        } else if (opcao == 'e' || opcao == 'E') {

            removerPokemon();

        } else if (opcao == 'f' || opcao == 'F') {

            listarPokemonsPorNome();

        } else if (opcao == 'g' || opcao == 'G') {

            listarPokemonsPorTipo();

        } else if (opcao == 'h' || opcao == 'H') {

            contarPokemonsPorTipo();

        } else if (opcao == 'i' || opcao == 'I') {

            encontrarPokemonsProximos();

        } else if (opcao == 's' || opcao == 'S') {

            cout << "Encerrando a Pokedex..." << endl;

            break;

        } else {

            cout << "Opcao invalida! Digite uma letra do menu." << endl;
        }
    }
}

// LIBERACAO DA MEMORIA
// Percorre a arvore e libera cada no alocado dinamicamente com new.
// A chamada recursiva libera primeiro os filhos e depois o proprio no.
void liberarArvore(No *raiz) {

    if (raiz == NULL) {
        return;
    }

    liberarArvore(raiz->esquerda);
    liberarArvore(raiz->direita);

    delete raiz;
}

// FUNCAO PRINCIPAL
// A main chama o menu, que controla a execucao do programa.
// Quando a entrada acaba (Ctrl+Z / fim do arquivo), lerLinha faz "throw 0";
// o catch abaixo recebe esse aviso e encerra o programa normalmente.
// Sem o try/catch o programa fechava com erro (terminate called...).
int main() {

    try {

        menu();

    } catch (int) {

        cout << endl << "Fim da entrada. Encerrando a Pokedex..." << endl;
    }

    // libera a memoria de todos os Pokemons antes de terminar
    // (vale tanto para a saida pelo "s" quanto para o fim da entrada)
    liberarArvore(raizNome);
    raizNome = NULL;

    return 0;
}