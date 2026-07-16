import csv
import sys


def main():

    # Check for command-line usage
    if len(sys.argv) != 3:
        print("Usage: python dna.py csv_file dna_sequence")
        sys.exit(1)

    # Read database file into a variable
    with open(sys.argv[1]) as csv_file:
        # DictReader's basic structure:
        # [ {"name": "Alice", "AGATC": "2", "AATG": "8", "TATC": "3"}
        #   {"name": "Bob", "AGATC": "4", "AATG": "1", "TATC": "5"}
        #   {"name": "Charlie", "AGATC": "3", "AATG": "2", "TATC": "5"} ]

        # Reader for the CSV
        csv_reader = csv.DictReader(csv_file)

        # Read DNA sequence file into a variable
        txt_file = open(sys.argv[2])
        dna_sequence = txt_file.read()
        txt_file.close()

        # Find longest match of each STR in DNA sequence
        sequences_count = {k: 0 for k in csv_reader.fieldnames if k != "name"}
        for k in sequences_count:
            sequences_count[k] = longest_match(dna_sequence, k)

        # Check database for matching profiles
        match_found = False
        for row in csv_reader:
            if {k: int(v) for k, v in row.items() if k != "name"} == sequences_count:
                match_found = True
                print(row["name"])
                break

        # If no match was found
        if match_found == False:
            print("No match")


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

    # After checking for runs at each character in sequence, return longest run found
    return longest_run


main()
