import csv
import sys


def main():

    # TODO: Check for command-line usage
    if len(sys.argv) != 3:
        sys.exit('Usage: python dna.py FILENAME(CSV) FILENAME(TXT)')
    # TODO: Read database file into a variable
    database = []
    try:
        with open(sys.argv[1]) as the_file:
            csvread = csv.DictReader(the_file)
            key_list = csvread.fieldnames
            for row in csvread:
                database.append(row)
    except IOError:
        sys.exit('Please input valid filename(CSV)')

    # TODO: Read DNA sequence file into a variable
    try:
        with open(sys.argv[2], 'r') as file:
            sequence = file.read()
    except IOError:
        sys.exit('Please input valid filename(TXT)')

    # TODO: Find longest match of each STR in DNA sequence
    keys = {}
    keyl = key_list
    for i in range(1, len(keyl)):
        key = keyl[i]
        if key in sequence:
            keys[key] = longest_match(sequence, key)

    # TODO: Check database for matching profiles
    match = False
    for i in range(0, len(database)):
        for y in range(1, len(keyl)):
            try:
                if int(database[i][keyl[y]]) != keys[keyl[y]]:
                    break
            except KeyError:
                break
            if y == len(keyl) - 1:
                print(database[i]['name'])
                match = True
                break
    if match == False:
        print('no match')
        

def longest_match(sequence, subsequence):
    """Returns length of longest run of subsequence in sequence."""

    # Initialize variables
    longest_run = 0
    subsequence_length = len(subsequence)
    sequence_length = len(sequence)

    # Check each character in sequence for most consecutive runs of subsequence
    for i in range(sequence_length):

        # Initialize count of consecutive runs
        count = 0

        # Check for a subsequence match in a "substring" (a subset of characters) within sequence
        # If a match, move substring to next potential match in sequence
        # Continue moving substring and checking for matches until out of consecutive matches
        while True:

            # Adjust substring start and end
            start = i + count * subsequence_length
            end = start + subsequence_length

            # If there is a match in the substring
            if sequence[start:end] == subsequence:
                count += 1

            # If there is no match in the substring
            else:
                break

        # Update most consecutive matches found
        longest_run = max(longest_run, count)

    # After checking for runs at each character in seqeuence, return longest run found
    return longest_run


main()
