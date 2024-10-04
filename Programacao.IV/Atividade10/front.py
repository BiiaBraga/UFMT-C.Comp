#____bibliotecas____#
import os
from flask import Flask, render_template, redirect, url_for, session, flash
from livereload import Server
from flask_wtf import FlaskForm
from wtforms import StringField, SubmitField, DecimalField
from wtforms.validators import DataRequired
from flask_sqlalchemy import SQLAlchemy     #Framework de banco de dados relacional que suporta vários tipos de BD
from flask_migrate import Migrate
from flask_bootstrap import Bootstrap5

basedir = os.path.abspath(os.path.dirname(__file__))

app = Flask(__name__)
app.config['SQLALCHEMY_DATABASE_URI'] = 'sqlite:///' + os.path.join(basedir, 'data.sqlite')
app.config['SQLALCHEMY_TRACK_MODIFICATIONS'] = False
app.config['SECRET_KEY'] = 'NOVA SENHA SUPER SECRETA'
bootstrap = Bootstrap5(app)
db = SQLAlchemy(app)



#___Formulário para cadastrar produtos___#
class ProdutoForm(FlaskForm):
    nome = StringField('Insira o nome do produto:', validators=[DataRequired()])
    marca = StringField('Marca do produto:', validators=[DataRequired()])
    valor = DecimalField('Valor do produto', validators=[DataRequired()])
    submit = SubmitField('Cadastrar produto')

#_____Tabela de Produtos____#
class Produto(db.Model):
    __tablename__ = 'produtos'
    id = db.Column(db.Integer, primary_key=True)                    #chave primaria do tipo inteiro
    nome = db.Column(db.String(64), nullable=False)                 #tipo string, não aceita NULL
    marca = db.Column(db.String(64), nullable=False)                #tipo string, não aceita NULL
    valor = db.Column(db.Float, nullable=False)                     #tipo float, não aceita NULL

    def __repr__(self):
        return f'<Produto {self.nome}>'


@app.shell_context_processor
def make_shell_context():
    return dict(db=db, Produto=Produto)

@app.route('/')
def index():
    db.create_all()
    return render_template('index.html')

@app.route('/cadastrar', methods=['GET', 'POST'])
def cadastrar():
    form = ProdutoForm()
    if form.validate_on_submit():
        produto = Produto(nome=form.nome.data, marca=form.marca.data, valor=form.valor.data)
        db.session.add(produto)
        db.session.commit()     #confirma a adiçào do produto no bd
        flash('Produto cadastrado com sucesso!', 'success')
        return redirect(url_for('cadastrar'))
    return render_template('cadastrar.html', form=form)

@app.route('/listar')
def listar():
    produtos = Produto.query.all()  #tentativa de consulta (query) --> retorna todos os produtos(all)
    return render_template('listar.html', produtos=produtos)


migrate = Migrate(app,db)

server = Server(app.wsgi_app)
server.watch('templates/')
server.serve()