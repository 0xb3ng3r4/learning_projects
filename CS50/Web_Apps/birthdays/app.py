import os

from cs50 import SQL
from flask import Flask, flash, jsonify, redirect, render_template, request, session

# Configure application
app = Flask(__name__)

# Ensure templates are auto-reloaded
app.config["TEMPLATES_AUTO_RELOAD"] = True

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///birthdays.db")

MONTHS = []
for i in range(1, 13):
     MONTHS.append(i)
DAYS = []
for i in range(1, 32):
     DAYS.append(i)

@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/", methods=["GET", "POST"])
def index():
    if request.method == "POST":

        # TODO: Add the user's entry into the database lower cased months
        name = request.form.get("name")
        month = int(request.form.get("month"))
        day = int(request.form.get("day"))
        if not name or month not in MONTHS or day not in DAYS:
            return redirect("/")
        db.execute("INSERT INTO birthdays (name, month, day) VALUES(?, ?, ?)", name.capitalize(), month, day)
        return redirect("/")


    else:
        # TODO: Display the entries in the database on index.html
            birthdays = db.execute("SELECT * FROM birthdays")
            return render_template("index.html", birthdays=birthdays)


