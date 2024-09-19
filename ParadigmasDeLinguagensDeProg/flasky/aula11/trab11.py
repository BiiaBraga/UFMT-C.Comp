import os
from flask import Flask, render_template, redirect, url_for, flash
from livereload import Server
from flask_wtf import FlaskForm
from wtforms import StringField, SubmitField, DecimalField
from wtforms.validators import DataRequired
from flask_sqlalchemy import SQLAlchemy
from flask_migrate import Migrate
from flask_bootstrap import Bootstrap5

basedir = os.path.abspath(os.path.dirname(__file__))

app = Flask(__name__)
app.config['SQLALCHEMY_DATABASE_URI'] = 'sqlite:///'+os.path.join(basedir,'data.sqlite')
app.config['SQLALCHEMY_TRACK_MODIFICATIONS'] = False
app.config['SECRET_KEY'] = 'chave ultra secreta'
bootstrap = Bootstrap5(app)
db = SQLAlchemy(app)


class ProdutoForm(FlaskForm):
    name = StringField("Nome do produto: ",validators=[DataRequired()])
    marca = StringField("Marca do produto: ",validators=[DataRequired()])
    preco = DecimalField("Preço do produto: ",validators=[DataRequired()])
    submit = SubmitField('Enviar')

class Produtos(db.Model):
    __tablename__ = 'Produtos'
    id = db.Column(db.Integer, primary_key=True)
    name = db.Column(db.String(64), nullable=False)
    marca = db.Column(db.String(64), nullable=False)
    preco = db.Column(db.Float, nullable=False) 

    def __repr__(self):
        return '<Produto %r>' % self.name

@app.shell_context_processor
def make_shell_context():
    return dict(db=db, Produtos=Produtos)

@app.route('/')
def index():
    db.create_all()
    #return render_template('index_db.html',form=form, name=session.get('name'),known=session.get('known',False))
    return render_template('index.html')

@app.route('/list')
def list():
    #db.create_all()
    lista = Produtos.query.all()
    return render_template('list.html',list=lista)

@app.route('/cadastro', methods=['GET', 'POST'])
def cadastro():
    form = ProdutoForm()
    if form.validate_on_submit():
        produto = Produtos(name=form.name.data, marca=form.marca.data, preco=form.preco.data)
        db.session.add(produto)
        db.session.commit()     
        flash('O produto foi cadastrado com sucesso!', 'success')
        return redirect(url_for('cadastro'))
    return render_template('cadastro.html', form=form)

migrate = Migrate(app,db)

server = Server(app.wsgi_app)
server.watch('templates/')
server.serve()