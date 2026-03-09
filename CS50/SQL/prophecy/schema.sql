CREATE TABLE students2 (
    id INTEGER,
    student_name TEXT,
    PRIMARY KEY(id)
);

CREATE TABLE houses (
    house_id INTEGER,
    house TEXT,
    head TEXT,
    PRIMARY KEY(house_id)
);

CREATE TABLE house_assignments (
    student_id INTEGER,
    house_id INTEGER,
    FOREIGN KEY(house_id) REFERENCES houses(house_id)
    FOREIGN KEY(student_id) REFERENCES students2(id)
);
INSERT INTO students2 (id, student_name) SELECT id, student_name FROM students;
UPDATE houses SET house_id = NULL;
INSERT INTO houses (house_id, house, head) SELECT ROW_NUMBER() OVER (ORDER BY house) AS house_id, house, head FROM(SELECT DISTINCT house, head FROM students) subquery; --SELECT DISTINCT will select each unique house name once
INSERT INTO house_heads (house_id, )
