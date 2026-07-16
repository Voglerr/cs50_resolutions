#include <cs50.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int number_length(long long_num);
int get_digit(long number, int length, int position);
string get_card_type(long card_number);
int luhn_algorithm(long card_number);

int main(void)
{
    long user_credit_card = get_long("Number: ");
    printf("%s\n", get_card_type(user_credit_card));
}

int number_length(long long_num)
{
    int length = 1;
    while (true)
    {
        // Using truncation division to achieve this
        if (((long_num) / (long) pow(10, length)) == 0)
        {
            break;
        }

        length++;
    }

    return length;
}

int get_digit(long number, int length, int position)
{
    // Remove the part on the left of the number
    long tmp = number % (long) pow(10, position);
    // Remove the part on the right
    int digit = tmp / pow(10, position - 1);
    return digit;
}

string get_card_type(long card_number)
{
    if (luhn_algorithm(card_number) == 0)
    {
        return "INVALID";
    }

    int length = number_length(card_number);
    int first_digit = get_digit(card_number, length, length);
    int first_two_digits = (int) (card_number / (long) pow(10, length - 2));

    // Visa: 13 or 16 digits, start with 4
    if (first_digit == 4 && (length == 13 || length == 16))
    {
        return "VISA";
    }

    // Amex: 15 digits, start with 34 or 37
    else if ((first_two_digits == 34 || first_two_digits == 37) && length == 15)
    {
        return "AMEX";
    }

    // MasterCard: 16 digits, start with 51, 52, 53, 54, or 55
    else if (first_two_digits >= 51 && first_two_digits <= 55 && length == 16)
    {
        return "MASTERCARD";
    }

    return "INVALID";
}

int luhn_algorithm(long card_number)
{
    /*
       Luhn's Algorithm:

           1- Multiply every other digit by 2, starting with the number’s second-to-last digit, and
       then add those products’ digits together. 2- Add the sum to the sum of the digits that
       weren’t multiplied by 2. 3- If the total’s last digit is 0 (or, put more formally, if the
       total modulo 10 is congruent to 0), the number is valid!
   */

    // 1- Multiply every other digit by 2, starting with the number’s second-to-last digit, and
    // then add those products’ digits together.
    int length = number_length(card_number);
    int first_sum = 0;
    int tmp = 0;
    for (int i = 2; i <= length; i += 2)
    {
        tmp = get_digit(card_number, length, i) * 2;
        first_sum += get_digit(tmp, length, 1);
        if (tmp >= 10)
        {
            first_sum += get_digit(tmp, length, 2);
        }
    }

    // 2- Add the sum to the sum of the digits that
    // weren’t multiplied by 2.
    int second_sum = 0;
    for (int i = 1; i <= length; i += 2)
    {
        second_sum += get_digit(card_number, length, i);
    }
    int total_sum = first_sum + second_sum;

    // 3- If the total’s last digit is 0 (or, put more formally, if the
    // total modulo 10 is congruent to 0), the number is valid!
    if (total_sum % 10 == 0)
    {
        return 1;
    }

    else
    {
        return 0;
    }
}
