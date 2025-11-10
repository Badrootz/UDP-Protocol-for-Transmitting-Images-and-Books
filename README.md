client.c
- apelează funcțiile specifice fiecărei comenzi
- se verifică dacă utilizatorul este deja logat, dacă are acces la library, și dacă este admin sau nu

utils.c
- login_user, login_admin, logout_user, logout_admin trimit cereri POST sau GET către server și gestionează cookie-urile și token-ul JWT
- get_access trimite o cerere GET și extrage token-ul JWT doar pentru admin
- get_movies, get_movie, add_movie, update_movie, delete_movie trimit cereri către server cu token-ul JWT
- se valideaza input-urile de tip:an, rating, id
- update_movie se ocupă de modificarea datelor
- add_collection trimite întâi un POST pentru a crea colecția, apoi apelează add_movie_to_collection pentru fiecare film
- get_collections și get_collection afiseaza detalii despre colectii
- delete_collection șterge mai întâi toate filmele din colecție prin delete_movie_from_collection, apoi colecția în sine
- add_user, get_users, delete_user sunt utilizate pentru gestionerea userilor, lucru pe care il poate face doar adminul

requests.c
- conține funcții pentru construirea cererilor HTTP de tip GET, POST și DELETE

parson.c
- am folosit https://github.com/kgabis/parson
- m-a ajutat pentru crearea si parsarea obiectelor JSON, care sunt string-uri din care pot accesa tot felul de valori