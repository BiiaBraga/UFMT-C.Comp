from database import db

class movie(db.Model):
    id = db.Column(db.Integer, primary_key=True)
    titulo = db.Column(db.String(100), nullable=False)
    ano = db.Column(db.Integer, nullable=False)
    atores = db.Column(db.String(100), nullable=True)  
    poster_url = db.Column(db.String(200), nullable=True)

    def __repr__(self):
        return f'<movie {self.name}>'
