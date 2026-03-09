promt = input("Greeting: ")
promt = promt.split()[0]
promt = "".join(c for c in promt if c.isalpha())
if promt.lower() in ["hello"]:
    price = 0
elif promt.lower()[0] in ["h"] and promt.lower() not in ["hello"]:
    price = 20
else:
    price = 100

print("$" + str(price))
