# TODO
import re

def luhn_algorithm(num):
    num = [int(x) for x in num]
    checksum = 0

    num = num[::-1]
    for i in range(len(num)):
        if i % 2 == 1:
            num[i] *= 2
        if num[i] > 9:
            num[i] -= 9
        checksum += num[i]

    return checksum % 10 == 0

def get_card_type(num):
    card_types = {
        "VISA": r"^4[0-9]{12}(?:[0-9]{3})?$",
        "MASTERCARD": r"^5[1-5][0-9]{14}$",
        "AMEX": r"^3[47][0-9]{13}$",
    }

    for card_type, pattern in card_types.items():
        if re.match(pattern, num):
            return card_type
    return "INVALID"

def verify(num):
    if luhn_algorithm(num):
        return get_card_type(num)
    else:
        return 'INVALID'

number = input('Number: ').strip()
print(verify(number))
