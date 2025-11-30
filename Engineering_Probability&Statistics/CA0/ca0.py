import math
import pandas as pd
from hazm import *
from hazm import word_tokenize
from sklearn.feature_extraction.text import CountVectorizer

PUNCTUATIONS = ['.', '،', '»', '«', '…', ')', '(', '-', ']', '[', '}', '{', '*', '&', '^', '%', '$', '#', '@', '!', '?', '/',
                '|', '_', '>', '<']


def word_is_new(unique_words, new_word):
    for word in unique_words:
        if word == new_word:
            return False
    return True

def find_word_first_index(unique_words, word):
    for i in range(len(unique_words)):
        if word == unique_words[i]:
            return i

def find_word_second_index(categories, category):
    for i in range(len(categories)):
        if category == categories[i]:
            return i

def update_bow(bow, first_index, second_index):
    bow[first_index][second_index] += 1 

def category_is_new(categories, new_category):
    for category in categories:
        if category == new_category:
            return False
    return True

def create_dict(bow, words):
    result_dict = {}
    for i in range(len(bow)):
        new_word = words[i]
        result_dict.update({new_word : bow[i]})
    return result_dict

def lemmatize_words(word_list):
    for i in range(len(word_list)):
        word_list[i] = stemmer.stem(word_list[i])
        word_list[i] = lemmatizer.lemmatize(word_list[i])

def remove_stop_words(word_list, sw_df):
    for word in word_list:
        if word in sw_df.values or word.isnumeric() or word in PUNCTUATIONS:
            word_list.remove(word)


unique_words = []
categories = []
word_repetitions_in_categories = []

df_train = pd.read_csv("books_train.csv")
stop_words = pd.read_csv("sw.csv")

for index, row in df_train.iterrows():
    category = df_train.at[index, "categories"]
    if category_is_new(categories, category):
        categories.append(category)
    else:
        pass

normalizer = Normalizer()
lemmatizer = Lemmatizer()
stemmer = Stemmer()
i =0
for index, row in df_train.iterrows():
    category = df_train.at[index, "categories"]
    df_train.at[index, "description"] = normalizer.normalize(row["description"])
    df_train.at[index, "description"] = word_tokenize(df_train.at[index, "description"])
    lemmatize_words(df_train.at[index, "description"])
    remove_stop_words(df_train.at[index, "description"], stop_words)
    for word in df_train.at[index, "description"]:
        if word_is_new(unique_words, word):
            unique_words.append(word)
            word_repetitions_in_categories.append([0, 0, 0, 0, 0, 0])
            word_first_index = len(unique_words) - 1
        else:
            word_first_index = find_word_first_index(unique_words, word)
        word_second_index = find_word_second_index(categories, category)
        update_bow(word_repetitions_in_categories, word_first_index, word_second_index)

bow_dict = create_dict(word_repetitions_in_categories, unique_words)
bow_df = pd.DataFrame(bow_dict, index=categories)

test_categories = []

df_test = pd.read_csv("books_test.csv")

for index, row in df_test.iterrows():
    category = df_test.at[index, "categories"]
    test_categories.append(category)

correct =0
for index, row in df_test.iterrows():
    words_appearance_probabilities_in_categories = []
    selected_category = None
    selected_prob = None
    df_test.at[index, "description"] = normalizer.normalize(row["description"])
    df_test.at[index, "description"] = word_tokenize(df_test.at[index, "description"])
    lemmatize_words(df_test.at[index, "description"])
    remove_stop_words(df_test.at[index, "description"], stop_words)

    for category in categories:
        alpha = 0.4
        total_prob = math.log(1/6)
        total_words_in_category = bow_df.loc[category].sum() + len(bow_df.columns)*alpha
        for word in df_test.at[index, "description"]:
            if word in bow_df:
                word_repetitions = bow_df.at[category, word] + alpha
                # without additive smoothing
                # word_repetitions = bow_df.at[category, word]
            else:
                continue
            # # without additive smoothing
            # if word_repetitions == 0:
            #     continue
            total_prob += math.log(word_repetitions / total_words_in_category)
        if selected_category == None:
            selected_category = category
        if selected_prob == None:
            selected_prob = total_prob
        if total_prob > selected_prob:
            selected_category = category
            selected_prob = total_prob
    if (selected_category == df_test.at[index, "categories"]):
        correct +=1
print ("cor= ", correct, "total = ", len(df_test), " percent = ", correct/len(df_test))