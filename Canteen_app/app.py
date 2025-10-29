from flask import Flask, render_template, request, redirect, url_for, flash
import sqlite3
import os

app = Flask(__name__)
app.secret_key = 'your_secret_key'  # Change this to a random secret key

DATABASE = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'canteen.db')

def get_db_connection():
    conn = sqlite3.connect(DATABASE)
    conn.row_factory = sqlite3.Row
    return conn

@app.route('/')
def home():
    return render_template('home.html')

@app.route('/register', methods=['GET', 'POST'])
def register():
    if request.method == 'POST':
        name = request.form['name']
        email_or_phone = request.form['email_or_phone']
        rfid_number = request.form['rfid_number']
        password = request.form['password'] # In a real app, hash this!

        conn = get_db_connection()
        try:
            conn.execute(
                'INSERT INTO users (name, email_or_phone, rfid_number, password) VALUES (?, ?, ?, ?)',
                (name, email_or_phone, rfid_number, password)
            )
            conn.commit()
            flash('Registration successful! Please log in.', 'success')
            return redirect(url_for('login'))
        except sqlite3.IntegrityError:
            flash('Email/phone or RFID number already exists.', 'danger')
        finally:
            conn.close()

    return render_template('register.html')

@app.route('/login', methods=['GET', 'POST'])
def login():
    if request.method == 'POST':
        email_or_phone = request.form['email_or_phone']
        password = request.form['password']

        conn = get_db_connection()
        user = conn.execute('SELECT * FROM users WHERE email_or_phone = ? AND password = ?', (email_or_phone, password)).fetchone()
        conn.close()

        if user:
            flash('Login successful!', 'success')
            # Here you would typically create a user session
            return redirect(url_for('home'))
        else:
            flash('Invalid credentials. Please try again.', 'danger')

    return render_template('login.html')

@app.route('/menu')
def menu():
    menu = {
        "Veg": {
            "Paneer Tikka": 30,
            "Veg Biryani": 60,
            "Aloo Paratha": 15,
            "Mushroom Curry": 40
        },
        "Non-Veg": {
            "Chicken Tikka": 50,
            "Chicken Biryani": 90,
            "Fish Curry": 60,
            "Butter Chicken": 70
        },
        "Snacks": {
            "French Fries": 30,
            "Onion Rings": 20,
            "Samosa": 20,
            "Pakora": 30
        },
        "Cool Drinks": {
            "Cola": 15,
            "Lemonade": 20,
            "Iced Tea": 30,
            "Orange Juice": 25
        }
    }
    return render_template('menu.html', menu=menu)

if __name__ == '__main__':
    app.run(debug=True)
