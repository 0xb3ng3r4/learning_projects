UPDATE shows SET title = upper(substr(title, 1, 1)) || substr(title, 2,LENGTH(title));
