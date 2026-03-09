from sys import exit
Total = 0
menu = {
    "Baja Taco": 4.25,
    "Burrito": 7.50,
    "Bowl": 8.50,
    "Nachos": 11.00,
    "Quesadilla": 8.50,
    "Super Burrito": 8.50,
    "Super Quesadilla": 9.50,
    "Taco": 3.00,
    "Tortilla Salad": 8.00
}
while True:
    try:
        item = input("Item: ")
    except EOFError:
        exit(0)
    item = item.title()
    if item in menu:
        Total += menu[item]
        print('Total: $' + str(format(Total, '.2f')))
    elif item not in menu:
        continue
