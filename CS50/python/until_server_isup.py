import os
import time

# Simple script to ping a Unix server. It will keep pinging until the server is up.
def is_server_up(ip):
    response = os.system(f"ping -c 1 {ip}")
    # On Unix-like systems, ping returns 0 if the ping is successful, non-zero otherwise
    return response == 0

def ping_until_up(ip, interval=60):
    while not is_server_up(ip):
        print(f"Server {ip} is down. Checking again in {interval} seconds...")
        time.sleep(interval)
    print(f"Server {ip} is up!")

if __name__ == "__main__":
    ip_address = input("Enter target IP address: ")
    ping_until_up(ip_address)
