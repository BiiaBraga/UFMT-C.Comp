import requests
from database import db
from models import Movie
from app import create_app

app = create_app()

def populate_db():
    url = "https://imdb.iamidiotareyoutoo.com/search?q="  
    response = requests.get(url)
    data = response.json()

    with app.app_context():
        for item in data['descriptions']:
            movie_response = requests.get(item['url']).json()
            movie = movie(
                titulo=movie_response['#TITLE'],
                ano=movie_response['#YEAR'],
                types=movies_response['#ACTORS'],
                image_url=movie_response['#IMG_POSTER']
            )
            db.session.add(movie)
        db.session.commit()
        print("Banco de dados preenchido com sucesso!")

if __name__ == '__main__':
    populate_db()
