class Jar:
    def __init__(self, capacity=12):
        self.ccapacity = 12
        self.current_amm = 0

    def __str__(self):
        return 'current ammount: ' + str(self.current_amm)

    def deposit(self, n):
        self.current_amm += n

    def withdraw(self, n):
        self.current_amm -= n

    @property
    def capacity(self):
        return self.ccapacity

    @property
    def size(self):
        return self.current_amm

def main():
    jar = Jar()
    print('capacity: ' + str(jar.ccapacity))
    jar.deposit(5)
    print(str(jar))

main()

