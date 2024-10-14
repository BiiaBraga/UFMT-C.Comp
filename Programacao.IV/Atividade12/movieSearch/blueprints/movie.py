from flask import Blueprint, jsonify
from models import movie as movie_db
from database import db
import requests



movie_bp = Blueprint('movie', __name__)

@movie_bp.route('/movie/name/<string:movie_titulo>', methods=['GET'])
def get_movie_by_name(movie_titulo):
    movie = movie_db.query.filter(movie_db.titulo == movie_titulo).first()
    if movie:
        jsonresp=jsonify({
            'titulo': movie.titulo,
            'ano': movie.ano,
            'atores': movie.atores,
            'poster_url': movie.poster_url
        })
        return jsonresp
    else:
        url = f"https://imdb.iamidiotareyoutoo.com/search?q={movie_titulo}"  
        response = requests.get(url)
        data = response.json()

        for item in data['description']:
            #movie_response = requests.get(item['url']).json()
            movie = movie_db(
                titulo=item['#TITLE'],
                ano=item['#YEAR'],
                atores=item['#ACTORS'],
                poster_url=item['#IMG_POSTER']
            )
            db.session.add(movie)
        db.session.commit()

        jsonresp=jsonify({
            'titulo': movie.titulo,
            'ano': movie.ano,
            'atores': movie.atores,
            'poster_url': movie.poster_url
        })
        return jsonresp

    return jsonify({"error": "Filme não encontrado."}), 404
