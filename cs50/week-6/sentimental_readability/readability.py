from cs50 import get_string


def main():
    text = get_string("Text: ")
    index = calculate_grade(text)

    if index < 1:
        print("Before Grade 1")

    elif index < 16:
        print(f"Grade {index}")

    else:
        print("Grade 16+")


def calculate_grade(text):
    text_length = len(text)
    if text_length == 0:
        return 0

    # Calculate how many letters, words and sentences
    letters = 0
    words = 1
    sentences = 0

    for i in range(text_length):
        if text[i].isalpha():
            letters += 1

        # Words in this problem are every sequence of characters separated by spaces
        elif text[i] == ' ':
            words += 1

        # Sentences in this problem are every sequence of characters terminated by '!', '?' or '.'
        elif text[i] in ('?', '!', '.'):
            sentences += 1

    # L: letters per 100 words
    # S: sentences per 100 words
    l = letters * 100 / words
    s = sentences * 100 / words

    return coleman_liau_index(l, s)


# index = 0.0588 * L - 0.296 * S - 15.8 where L is the average number of letters
# per 100 words in the text, and S is the average number of sentences per 100 words in the
# text.
def coleman_liau_index(l, s):
    return round(0.0588 * l - 0.296 * s - 15.8)


if __name__ == "__main__":
    main()
