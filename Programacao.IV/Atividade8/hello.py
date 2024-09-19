from ensurepip import bootstrap
from wsgiref.validate import validator
from flask import Flask, render_template, redirect, url_for, session, flash
from livereload import Server
from flask_wtf import FlaskForm
from wtforms import StringField, SubmitField, RadioField, PasswordField, DateField
from wtforms.validators import DataRequired, Email, EqualTo
from flask_bootstrap import Bootstrap5


app = Flask(__name__)
app.debug = True
app.config['SECRET_KEY'] = 'chave secreta'
bootstrap = Bootstrap5(app)

class NameForm(FlaskForm):
	name = StringField("Nome Completo: ",validators=[DataRequired()])
	date = DateField("Data de Nascimento: ",validators=[DataRequired()])
	gender = RadioField('Sexo: ',choices=[('M','Masculino'),('F','Feminino')])
	email = StringField("Email:",validators=[Email()])
	password = PasswordField("Senha:",validators=[DataRequired()])
	passwordConfirmed = PasswordField("Confirme senha:",validators=[EqualTo("password")])
	submit = SubmitField('Enviar')

@app.route('/',methods=['GET','POST'])
def index():
	form = NameForm()
	if form.validate_on_submit():
		session['name'] = form.name.data#name = form.name.data
		form.name.data = ''
		flash('Formulário enviado com sucesso!')
		return redirect(url_for('index'))
	return render_template('index.html',form=form, name=session.get('name'))




server = Server(app.wsgi_app)
server.watch('templates/')
server.serve()
