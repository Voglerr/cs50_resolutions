from cs50 import get_int, get_string


def main():
    card_number = get_int("Number: ")
    print(get_card_type(card_number))


def get_card_type(card_number):
    if luhn_algorithm(card_number) == False:
        return "INVALID"

    card_number_str = str(card_number)
    length = len(card_number_str)
    first_digit = int(card_number_str[0])
    first_two_digits = int(card_number_str[0:2])

    # Visa: 13 or 16 digits, start with 4
    if first_digit == 4 and (length == 13 or length == 16):
        return "VISA"

    # Amex: 15 digits, start with 34 or 37
    elif (first_two_digits == 34 or first_two_digits == 37) and length == 15:
        return "AMEX"

    # MasterCard: 16 digits, start with 51, 52, 53, 54, or 55
    elif first_two_digits >= 51 and first_two_digits <= 55 and length == 16:
        return "MASTERCARD"

    return "INVALID"


def luhn_algorithm(card_number):
    card_number_str = str(card_number)
    length = len(card_number_str)
    first_sum = 0
    tmp = 0

    # Multiply every other digit by 2, starting with the number’s second-to-last digit
    for i in range(length - 2, -1, -2):
        tmp = int(card_number_str[i]) * 2
        # Add those products’ digits together.
        first_sum += int(str(tmp)[0])
        if tmp >= 10:
            first_sum += int(str(tmp)[1])

    # Add the sum to the sum of the digits that
    # weren’t multiplied by 2.
    second_sum = 0
    for i in range(length - 1, -1, -2):
        second_sum += int(card_number_str[i])

    # If the total’s last digit is 0 (or, put more formally, if the
    # total modulo 10 is congruent to 0), the number is valid!
    total_sum = first_sum + second_sum
    if (total_sum % 10 == 0):
        return True

    return False


if __name__ == "__main__":
    main()
