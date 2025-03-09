# Projeto de Integração com API Pública

## Descrição
Este projeto é uma aplicação web desenvolvida com Flask e SQLite, que interage com uma API pública para buscar e exibir dados. A aplicação implementa um sistema de cache para otimizar consultas futuras e permite que usuários autenticados favoritem dados.

## API Pública Escolhida
A API escolhida para este projeto foi a [RAWG Video Games Database API](https://rawg.io/apidocs). Esta API fornece informações sobre jogos, incluindo detalhes como nome, descrição, data de lançamento, gêneros e plataformas. A escolha dessa API foi motivada pela riqueza de dados que oferece sobre o universo dos jogos, permitindo uma experiência interativa e interessante para os usuários.

## Funcionalidades

### Busca de Dados
- Os usuários podem buscar jogos usando um formulário na interface.
- A aplicação verifica se os dados solicitados já estão armazenados no banco de dados. Se os dados estiverem disponíveis, eles são recuperados diretamente do banco.
- Caso os dados não estejam armazenados, a aplicação faz uma requisição à API, retorna os dados ao usuário e os armazena no banco de dados para futuras consultas.
- **Importante**: Ao buscar jogos que já foram armazenados no banco de dados, a busca deve ser feita utilizando o nome completo e correto do jogo, respeitando letras MAIÚSCULAS e minúsculas.

### Cache de Dados
- A aplicação implementa um sistema de cache eficiente, verificando se os dados existem no banco de dados antes de fazer novas requisições à API.
- Os dados já armazenados são reutilizados em futuras requisições, reduzindo a latência e melhorando a performance.

### Sistema de Favoritos
- Usuários autenticados podem favoritar jogos.
- Cada usuário tem sua própria lista de favoritos, que é exibida na página "Perfil".
- Os usuários podem remover jogos da sua lista de favoritos a qualquer momento.

## Implementação

### Tecnologias Utilizadas
- **Flask**: Framework web utilizado para desenvolver a aplicação.
- **SQLite**: Banco de dados local utilizado para armazenar dados da aplicação.
- **Jinja2**: Sistema de templates utilizado para renderizar as páginas da aplicação.
- **JavaScript**: Para implementar requisições assíncronas e melhorar a interatividade da aplicação.

### Autenticação
- O sistema de login e registro de usuários foi implementado, garantindo que as senhas sejam armazenadas de forma segura usando hashing.

## Execução do Projeto

### Pré-requisitos

Antes de executar a aplicação, você precisa ter o Python 3 instalado em seu sistema. Você pode baixar e instalar o Python 3 a partir do site oficial:

- [Download do Python 3](https://www.python.org/downloads/)


### Passos para Execução

1. **Navegue até o diretório do projeto:**:
   cd <nome-do-diretorio>

2. **Crie um ambiente virtual**:
   python3 -m venv flask

3. **Ative o ambiente virtual**:
   source flask/bin/activate

4. **Instale as dependências do projeto**:
   pip install -r requirements.txt

5. **Configure a variável de ambiente para o Flask**:
   export FLASK_APP=flasky.py

6. **Acesse o shell do Flask**:
   flask shell

7. **Crie as tabelas no banco de dados**:
   db.create_all()

8. **Saia do shell do Flask**:
   exit()

9. **Execute a aplicação**:
   flask run

10. **Acesse a aplicação em seu navegador**:
   Abra http://127.0.0.1:5000/ em seu navegador
