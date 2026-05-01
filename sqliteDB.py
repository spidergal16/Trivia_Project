import sqlite3
import requests
import html

SQLITE_FILE_NAME = "TriviaServer/TriviaDB.sqlite"

API_URL = "https://opentdb.com/api.php?amount=10&type=multiple"


def add_questions_to_db():
    http_response = requests.get(API_URL)
    response_data = http_response.json()

    with sqlite3.connect(SQLITE_FILE_NAME) as sqlConnection:
        sqlConnection.row_factory = sqlite3.Row

        sql_cursor = sqlConnection.cursor()

        if response_data['response_code'] == 0:
            for value in response_data['results']:
                current_question = html.unescape(value['question'])
                right_answer = html.unescape(value['correct_answer'])
                wrong_answers = html.unescape(value['incorrect_answers'])

                sql_cursor.execute("INSERT INTO QUESTIONS (QUESTION_TEXT) VALUES (?);", (current_question,))
                sqlConnection.commit()

                sql_cursor.execute("SELECT ID FROM QUESTIONS WHERE QUESTION_TEXT = ?;", (current_question,))
                result_row = sql_cursor.fetchone()
                result_id = result_row["ID"]

                sqlConnection.execute("INSERT INTO ANSWERS (QUESTION_ID, ANSWER_TEXT, IS_RIGHT) VALUES (?, ?, ?);", (result_id, right_answer, 1))

                for i in range(3):
                    sqlConnection.execute("INSERT INTO ANSWERS (QUESTION_ID, ANSWER_TEXT, IS_RIGHT) VALUES (?, ?, ?);", (result_id, wrong_answers[i], 0))

                sqlConnection.commit()


def main():
    add_questions_to_db()


if __name__ == '__main__':
    main()
