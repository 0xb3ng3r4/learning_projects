import csv
import datetime
import pytz
import requests
import subprocess
import urllib
import uuid
import time

from flask import redirect, render_template, session
from functools import wraps


def apology(message, code=400):
    """Render message as an apology to user."""
    def escape(s):
        """
        Escape special characters.

        https://github.com/jacebrowning/memegen#special-characters
        """
        for old, new in [("-", "--"), (" ", "-"), ("_", "__"), ("?", "~q"),
                         ("%", "~p"), ("#", "~h"), ("/", "~s"), ("\"", "''")]:
            s = s.replace(old, new)
        return s
    return render_template("apology.html", top=code, bottom=escape(message)), code


def login_required(f):
    """
    Decorate routes to require login.

    http://flask.pocoo.org/docs/0.12/patterns/viewdecorators/
    """
    @wraps(f)
    def decorated_function(*args, **kwargs):
        if session.get("user_id") is None:
            return redirect("/login")
        return f(*args, **kwargs)
    return decorated_function


def lookup(symbol):
    """Look up quote for symbol."""

    # Prepare API request
    symbol = symbol.upper()
    end = datetime.datetime.now(pytz.timezone("US/Eastern"))
    start = end - datetime.timedelta(days=7)

    # Yahoo Finance API
    url = (
        f"https://query1.finance.yahoo.com/v7/finance/download/{urllib.parse.quote_plus(symbol)}"
        f"?period1={int(start.timestamp())}"
        f"&period2={int(end.timestamp())}"
        f"&interval=1d&events=history&includeAdjustedClose=true"
    )
    print("URL: ", url)

    # Query API
    try:
        response = requests.get(url, cookies={"session": str(uuid.uuid4())}, headers={"User-Agent": "python-requests", "Accept": "*/*"})
        response.raise_for_status()
        print("Response txt: ", response.text)

        # CSV header: Date,Open,High,Low,Close,Adj Close,Volume
        quotes = list(csv.DictReader(response.content.decode("utf-8").splitlines()))
        if not quotes:
            print("No quotes found for symbol:", symbol)
            return none

        quotes.reverse()
        price = round(float(quotes[0]["Adj Close"]), 2)

        time.sleep(5)
        return {
            "name": symbol,
            "price": price,
            "symbol": symbol
        }
    except requests.RequestException as e:
        print("RequestException:", e)  # More specific error message
        return None
    except ValueError as e:
        print("ValueError:", e)  # More specific error message
        return None
    except KeyError as e:
        print("KeyError:", e)  # More specific error message
        return None
    except IndexError as e:
        print("IndexError:", e)  # More specific error message
        return None


def usd(value):
    """Format value as USD."""
    return f"${value:,.2f}"
