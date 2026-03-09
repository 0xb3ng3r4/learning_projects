-- Keep a log of any SQL queries you execute as you solve the mystery.
-- GOALS: Thief Identity, Thief escape location, Thief's Accomplice (1)
-- Information, Month 7, day 28, street = 'Humphrey Street', Took place at 10:15 AM. 3 Witnesses,"each of their interview transcripts mentions the bakery",
-- Reading Crime scene reports:
SELECT description
FROM crime_scene_reports
WHERE street = 'Humphrey Street';

--Interview transcripts:
SELECT name, year, month, day
FROM interviews
WHERE transcript LIKE '%bakery%';
-- | Sometime within ten minutes of the theft, I saw the thief get into a car in the bakery parking lot and drive away.
-- If you have security footage from the bakery parking lot, you might want to look for cars that left
-- the parking lot in that time frame. |
-- | I don't know the thief's name, but it was someone I recognized.
-- Earlier this morning, before I arrived at Emma's bakery, I was walking by the ATM on Leggett Street and
-- saw the thief there withdrawing some money. |                                                                                                |
-- | As the thief was leaving the bakery, they called someone who talked to them for less than a minute.
-- In the call, I heard the thief say that they were planning to take the earliest flight out of Fiftyville tomorrow.
-- The thief then asked the person on the other end of the phone to purchase the flight ticket. |
+---------+------+-------+-----+
|  name   | year | month | day |
+---------+------+-------+-----+
| Ruth    | 2021 | 7     | 28  |
| Eugene  | 2021 | 7     | 28  |
| Raymond | 2021 | 7     | 28  |

--New Tasks: Bakery sec Logs, ATM on Leggett Street, Less than a min Phone call ("In the call, I heard the
-- thief say that they were planning to take the earliest flight out of Fiftyville tomorrow.
-- The thief then asked the person on the other end of the phone to purchase the flight ticket.")

--Bakery sec logs:
SELECT license_plate
FROM bakery_security_logs
WHERE year = 2021
AND month = 7
AND day = 28
AND hour = 10
AND activity = 'exit'
ORDER BY hour, minute;

--POSSIBLE SUSPECTS WITHIN TIME RANGE:
| 5P2BI95       |
| 94KL13X       |
| 6P58WS2       |
| 4328GD8       |
| G412CB7       |
| L93JTIZ       |
| 322W7JE       |
| 0NTHK55       |
| 1106N58       |

-- ATM transacs:
SELECT account_number, transaction_type, amount, day
FROM atm_transactions
WHERE year = 2021
AND month = 7
AND day = 28
AND atm_location = 'Leggett Street'
ORDER BY day, amount;
-- List of possible suspects:
/*
+----------------+------------------+--------+-----+
| account_number | transaction_type | amount | day |
+----------------+------------------+--------+-----+
| 28296815       | withdraw         | 20     | 28  |
| 25506511       | withdraw         | 20     | 28  |
| 81061156       | withdraw         | 30     | 28  |
| 26013199       | withdraw         | 35     | 28  |
| 28500762       | withdraw         | 48     | 28  |
| 49610011       | withdraw         | 50     | 28  |
| 76054385       | withdraw         | 60     | 28  |
| 16153065       | withdraw         | 80     | 28  |
+----------------+------------------+--------+-----+
*/
-- Bank Accounts
SELECT name
FROM people
WHERE id IN (
    SELECT person_id
    FROM bank_accounts
    JOIN atm_transactions ON bank_accounts.account_number =
    atm_transactions.account_number
    WHERE bank_accounts.account_number IN (
        SELECT account_number
        FROM atm_transactions
        WHERE year = 2021
        AND month = 7
        AND day = 28
        AND atm_location = 'Leggett Street'
        AND transaction_type = 'withdraw'
    )
);
--LIST OF WITHDRAWALS AT DAY OF ROBERY (SUSPECTS):
/*
+---------+
|  name   |
+---------+
| Kenny   |
| Iman    |
| Benista |
| Taylor  |
| Brooke  |
| Luca    |
| Diana   |
| Bruce   |
+---------+
*/
--CHECKING LICENSE PLATES OF 2 SUSPECTS TO MATCH WITH WITHDRAWALS:
SELECT name
FROM people
WHERE license_plate IN (
    '5P2BI95', '94KL13X',
    'P58WS2', '4328GD8',
    'G412CB7','L93JTIZ',
    '322W7JE', '0NTHK55'
);
-- SUSPECTS SEEN BOTH EXITING BAKERY AND WITHDRAWING MONEY IN THE MORNING:
SELECT *
FROM people
WHERE name IN(
    'Diana', 'Iman',
    'Luca', 'Bruce'
);
/*
+--------+-------+----------------+-----------------+---------------+
|   id   | name  |  phone_number  | passport_number | license_plate |
+--------+-------+----------------+-----------------+---------------+
| 396669 | Iman  | (829) 555-5269 | 7049073643      | L93JTIZ       |
| 467400 | Luca  | (389) 555-5198 | 8496433585      | 4328GD8       |
| 514354 | Diana | (770) 555-1861 | 3592750733      | 322W7JE       |
| 686048 | Bruce | (367) 555-5533 | 5773159633      | 94KL13X       |
+--------+-------+----------------+-----------------+---------------+
*/

--Checking for second suspect less than 1m phone call:
SELECT caller, receiver, duration
FROM phone_calls
WHERE caller IN (
    '(770) 555-1861',
    '(367) 555-5533',
    '(389) 555-5198',
    '(829) 555-5269'
)
AND year = 2021
AND month = 7
AND day = 28;

--2 CALLs MADE BY SUSPECTS LESS THAN 1M:
/*
+----------------+----------------+----------+
|     caller     |    receiver    | duration |
+----------------+----------------+----------+
| (367) 555-5533 | (375) 555-8161 | 45       | -- Bruce with Robin
| (770) 555-1861 | (725) 555-3243 | 49       | -- Diana with Philip
+----------------+----------------+----------+
*/
-- So only 2 suspects remain:
-- | 514354 | Diana | (770) 555-1861 | 3592750733      | 322W7JE       |
-- | 686048 | Bruce | (367) 555-5533 | 5773159633      | 94KL13X       |
--Checking for reciever:
SELECT *
FROM people
WHERE phone_number IN(
    '(725) 555-3243',
    '(375) 555-8161'
);

-- Suspects #2:
/*
+--------+--------+----------------+-----------------+---------------+
|   id   |  name  |  phone_number  | passport_number | license_plate |
+--------+--------+----------------+-----------------+---------------+
| 847116 | Philip | (725) 555-3243 | 3391710505      | GW362R6       |
| 864400 | Robin  | (375) 555-8161 | NULL            | 4V16VO0       |
+--------+--------+----------------+-----------------+---------------+
*/

--Checking for flights going out fiftyville next morning:
SELECT full_name, abbreviation, city
FROM airports
WHERE id IN (
    SELECT destination_airport_id
    FROM flights
    WHERE year = 2021
    AND month = 7
    AND id = (
        SELECT flight_id
        FROM passengers
        WHERE passport_number IN (
            3592750733, 3391710505,
            5773159633, NULL
        )
    )
);
-- Destination criminals went to:
/*
+-------------------+--------------+---------------+
|     full_name     | abbreviation |     city      |
+-------------------+--------------+---------------+
| LaGuardia Airport | LGA          | New York City |
+-------------------+--------------+---------------+
*/
--Crime solved Niggers r gonna go to prision

