# TODO
text = input('Text: ')

letters = len(''.join(char for char in text if char.isalpha()))
words = len(text.split())
sentences = sum(1 for char in text if char in '!.?')
L = (letters / words) * 100
S = (sentences / words) * 100
grade_level = round((0.0588 * L) - (0.296 * S) - 15.8)
if grade_level >= 16:
    print('Grade 16+')
elif grade_level < 1:
    print('Before Grade 1')
else:
    print('Grade ' + str(grade_level))
