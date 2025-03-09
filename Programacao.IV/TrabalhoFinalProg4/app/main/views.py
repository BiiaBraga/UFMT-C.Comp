from flask import render_template, redirect, url_for, flash, request, jsonify
from . import main
from flask_login import login_required, current_user
from ..models import User, Game, Favorite
from .forms import EditProfileForm
from .. import db
import requests
from datetime import datetime

@main.route('/', methods=['GET', 'POST']) 
def index():
    #return redirect(url_for(main.index)) 
    return render_template('index.html')

@main.route('/busca')
def busca():
    return render_template('busca.html')

@main.route('/user/<username>')
def user(username):
    user = User.query.filter_by(username=username).first_or_404()
    favoritos = get_user_favorites()  
    return render_template('user.html', user=user, favoritos=favoritos)

@main.route('/edit-profile', methods=['GET', 'POST'])
@login_required
def edit_profile():
    form = EditProfileForm()
    if form.validate_on_submit():
        current_user.name = form.name.data
        current_user.location = form.location.data
        current_user.about_me = form.about_me.data
        db.session.add(current_user._get_current_object())
        db.session.commit()
        flash('Your profile has been updated.')
        return redirect(url_for('.user', username=current_user.username))
    form.name.data = current_user.name
    form.location.data = current_user.location
    form.about_me.data = current_user.about_me
    return render_template('edit_profile.html', form=form)

def get_game_from_db(game_name):
    return Game.query.filter(Game.name.ilike(f"%{game_name}%")).first()

def save_game_to_db(game_info):
    release_date_str = game_info['release_date']
    try:
        rrelease_date_str = game_info['release_date']
        release_date = datetime.strptime(release_date_str, '%Y-%m-%d').date() if release_date_str != 'N/A' else None
    except ValueError:
        release_date = None  

    new_game = Game(
        name=game_info['name'],
        rating=game_info.get('rating', None),
        release_date=release_date,
        genres=", ".join(game_info['genres']),
        platforms=", ".join(game_info['platforms']),
        image_url=game_info['image_url']
    )
    db.session.add(new_game)
    db.session.commit()
    return new_game

@main.route('/game', methods=['POST'])
def get_game_info():
    game_name = request.form.get('game')
    if not game_name:
        return jsonify({'error': 'Nome do jogo não informado.'}), 400

    # Busca no banco de dados
    game = get_game_from_db(game_name)
    if game:
        is_favorited = False
        if current_user.is_authenticated:
            is_favorited = Favorite.query.filter_by(user_id=current_user.id, game_id=game.id).first() is not None

        return jsonify({
            'id': game.id,
            'name': game.name,
            'rating': game.rating,
            'release_date': game.release_date,
            'genres': game.genres,
            'platforms': game.platforms,
            'image_url': game.image_url,
            'is_favorited': is_favorited
        })

    # Se não estiver no banco, fazer a requisição à API RAWG
    api_key = "766f6b1ecdc246b9952b302a4e1179ac"
    api_url = f"https://api.rawg.io/api/games?key={api_key}&search={game_name}"
    response = requests.get(api_url)

    if response.status_code != 200:
        return jsonify({'error': 'Jogo não encontrado.'}), 404

    games = response.json().get('results', [])
    if not games:
        return jsonify({'error': 'Nenhum jogo encontrado.'}), 404

    game_data = games[0]
    game_info = {
        'name': game_data.get('name', 'N/A'),
        'rating': game_data.get('rating', 'N/A'),
        'release_date': game_data.get('released', 'N/A'),
        'genres': [genre['name'] for genre in game_data.get('genres', [])] if 'genres' in game_data else [],
        'platforms': [platform['platform']['name'] for platform in game_data.get('platforms', [])] if 'platforms' in game_data else [],
        'image_url': game_data.get('background_image', 'N/A')
    }

    game = save_game_to_db(game_info)
    is_favorited = False  # Inicializa a variável

    if current_user.is_authenticated:
        is_favorited = Favorite.query.filter_by(user_id=current_user.id, game_id=game.id).first() is not None

    game_info['id'] = game.id
    game_info['is_favorited'] = is_favorited

    return jsonify(game_info)

@main.route('/favorito/<int:game_id>', methods=['POST'])
@login_required
def favorito_game(game_id):
    game = Game.query.get(game_id)
    if not game:
        return jsonify({'error': 'Jogo não encontrado.'}), 404

    favorito = Favorite.query.filter_by(user_id=current_user.id, game_id=game.id).first()
    if favorito:
        db.session.delete(favorito)
        db.session.commit()
        return jsonify({'message': 'Jogo removido dos favoritos.'}), 200
    else:
        new_favorito = Favorite(user_id=current_user.id, game_id=game.id)
        db.session.add(new_favorito)
        db.session.commit()
        return jsonify({'message': 'Jogo adicionado aos favoritos.'}), 200

def get_user_favorites():
    favorites = Favorite.query.filter_by(user_id=current_user.id).all()
    return [favorite.game for favorite in favorites]

@main.route('/favorites', methods=['GET'])
@login_required
def favoritos():
    favorito_games = get_user_favorites()
    return render_template('favoritos.html', favorito_games=favorito_games)

def get_game_from_db(game_name):
    return Game.query.filter_by(name=game_name).first()