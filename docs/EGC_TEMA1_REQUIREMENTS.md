# EGC 2026 — Tema 1, Gwent

Tema 1 cere implementarea, la alegere, a unuia dintre jocurile Gwent, Hearthstone și Genius Invokation TCG. Acest document acoperă cerințele comune și varianta Gwent din textul oficial furnizat pentru proiect.

- Responsabili: Maria-Anca Băluțoiu, Alexandra-Diana Chiper, Ioana-Cristina Chiper, Eduard-Andrei Radu și Vlad Novetschi.
- Lansare: 25 octombrie 2026. Termenul din enunț: 15 noiembrie 2026, ora 23:59.
- Aspectele pe care enunțul le lasă nespecificate sunt la alegerea studentului.

[Enunțul și baremul oficial](https://ocw.cs.pub.ro/courses/egc/teme/2026/01) · [Regulamentul general](https://ocw.cs.pub.ro/courses/egc/teme/regulament)

## Cerințe comune

### Tabla și cărțile

- Mâna jucătorului se afișează jos, cu fețele cărților vizibile. Mâna adversarului se afișează sus, cu spatele cărților la vedere și cu același aspect pentru toate. Tabla se află la mijloc, împărțită în două jumătăți, iar fiecare parte are un pachet.
- Fiecare carte este un dreptunghi colorat după tip și are un simbol geometric simplu care indică tipul. Proprietățile cărții se afișează lateral prin dreptunghiuri sau alte figuri geometrice. Spatele poate avea o umplere uniformă sau un model simplu.
- Aspectul tablei se poate adapta jocului și funcționalităților avansate sau bonus alese. Personalizarea este încurajată.

### Drag & drop

1. La apăsarea butonului stâng, selectează o carte din mână dacă cursorul este în dreptunghiul ei. Testul include marginile pe ambele axe.
2. Cât timp butonul rămâne apăsat, actualizează poziția cărții la fiecare mișcare a cursorului și deseneaz-o deasupra tuturor celorlalte elemente.
3. La eliberare, verifică prin același test dreptunghiular dacă cursorul este pe jumătatea proprie și în zona permisă de regulile jocului. La o plasare validă, cartea intră pe tablă și se aranjează automat. La o plasare invalidă, revine animat prin translație la poziția inițială din mână.

### Extragere și aranjare

- Fiecare jucător are un pachet, reprezentabil printr-o carte cu spatele la vedere sau dreptunghiuri suprapuse. O carte extrasă apare la pachet și ajunge prin translație la poziția ei în mână. Regulile jocului ales stabilesc când, cum și câte cărți se extrag.
- Ambele mâini se aranjează automat pe câte un rând centrat orizontal, cu distanță constantă între cărțile din același rând. La extragere sau la jucarea unei cărți, se recalculează pozițiile și cărțile rămase se deplasează progresiv la destinație, păstrându-și ordinea relativă.
- Aceeași aranjare automată și animată se aplică și pe tablă. Dacă sunt prea multe cărți, soluția poate micșora distanța, folosi mai multe rânduri sau preveni aglomerarea prin regulile jocului. Cărțile plasate trebuie să rămână vizibile.

## Gwent — cerințe de bază

- Ambii jucători pornesc cu un număr de puncte de viață și primesc aproximativ zece cărți din pachet. Numărul inițial de cărți poate fi ales. În timpul rundei nu se mai extrag cărți din pachet.
- În fiecare tură, jucătorul pune o carte prin drag & drop pe partea proprie. Adversarul alege aleator o carte din mână și o joacă pe partea sa. Cartea adversă apare cu spatele la vedere și se întoarce printr-o animație de rotire înaintea efectelor.
- După ambele plasări se aplică efectele cărților jucate acum și ale cărților rămase pe tablă din turele anterioare.
- Jocul se termină când viața unuia dintre jucători ajunge la zero sau când amândoi rămân fără cărți. La epuizarea cărților câștigă cel cu mai multă viață. Dacă amândoi ajung simultan la zero viață, partida este egală.
- Fiecare carte are un tip și o valoare `V`, stabilită pentru echilibrarea jocului. Alte cărți pot modifica valoarea. Cartea este distrusă când valoarea ajunge la zero. Simbolul geometric ar trebui să reflecte și categoria cărții.

| Permanente — toate trei sunt obligatorii | Efect |
| --- | --- |
| Damage, roșu | Scade viața adversarului cu `V`. |
| Heal, verde | Crește viața proprie cu `V`, până la viața maximă. |
| Shield, albastru | Absoarbe următoarele `V` puncte de damage primite. |

| Temporare — cel puțin trei la alegere pentru baza jocului | Efect |
| --- | --- |
| Spion, negru | Fură o carte aleatoare din mâna adversarului și o adaugă în mâna proprie. |
| Frost Weather, alb | Reduce cu 1 valoarea tuturor cărților jucate de adversar. |
| Clear Weather, galben | Anulează efectele de vreme active pentru ambii jucători. |
| War Horn, portocaliu | Dublează valoarea următoarei cărți jucate de același jucător, în tura următoare. |
| Scorch, mov | Anulează efectul cărții adversarului din tura curentă dacă valoarea ei este cel puțin `V`. |

După aplicarea efectului, o carte temporară pierde 1 din valoare și este distrusă la zero. Ordinea deterministă a efectelor este **Scorch → Spion → Clear Weather → Frost Weather → War Horn → Shield → Damage → Heal**.

Viața fiecărui jucător se afișează prin dreptunghiuri, câte unul pentru fiecare punct de viață. Enunțul menționează afișarea ca bară sau ca număr. La primirea a `x` puncte de damage dispar `x` dreptunghiuri de viață. Scutul activ se afișează separat, de exemplu cu dreptunghiuri de altă culoare.

## Gwent — cerințe avansate

### Lane-uri, vreme și cărți noi

- Fiecare jumătate de tablă are trei lane-uri orizontale. Melee este cel mai aproape de centru, urmat de Ranged și Siege. Fiecare carte are un atribut suplimentar care indică lane-ul permis. În timpul tragerii, lane-urile valide își schimbă culoarea. Eliberarea pe un lane invalid întoarce cartea în mână.
- Unele cărți temporare de vreme se plasează pe lane-ul specific lor. Celelalte cărți temporare se pot plasa oriunde. Frost afectează Melee. Ceața (Fog) afectează Ranged și Rain afectează Siege, cu efect similar celui de Frost.
- **Momeală.** Se trage peste o carte proprie de pe tablă și îi ia locul. Cartea înlocuită revine în mână și poate fi rejucată, cu aplicarea efectului din nou.
- **Medic.** Readuce în mână o carte aleatoare din pachetul de cărți folosite.

### Lider și evidențierea selecției

- Jucătorul își alege liderul înaintea meciului, dintr-un meniu în care liderii sunt afișați unul lângă altul și au forme geometrice distincte. Adversarul primește un lider aleator.
- Fiecare lider are o abilitate specială inspirată din joc, utilizabilă o singură dată pe meci. Liderul ales se afișează pe jumătatea jucătorului. Abilitatea se activează cu un clic pe liderul afișat lângă tablă, iar după folosire liderul devine gri.
- Exemplele din enunț sunt Foltest care anulează efectele de vreme, Emhyr care dezvăluie trei cărți aleatoare din mâna adversă, Eredin care dublează valorile tuturor cărților de pe Melee în tura curentă, Francesca care distruge cea mai puternică dintre cărțile adverse de pe Melee și Foltest care aplică War Horn pe Siege.
- Primul clic selectează liderul. Același lider se desenează încă o dată în spate, ușor mărit și într-o culoare de evidențiere. Enunțul dă ca exemple factorul 1,15 și culoarea albastră. Un singur lider poate fi selectat. Al doilea clic pe liderul selectat pornește jocul și afișează tabla și cărțile.

### Runde

- Meciul se câștigă cu două victorii din cel mult trei runde. O rundă se câștigă când viața unui jucător ajunge la zero. Viața din jocul de bază se resetează la începutul fiecărei runde.
- Fiecare jucător are două cristale afișate lângă lider. Cel care pierde o rundă pierde un cristal. Primul jucător fără cristale pierde meciul.
- Fiecare jucător începe cu zece cărți în mână. Mâinile se păstrează între runde și fiecare parte primește câte o carte la începutul rundelor 2 și 3. Tabla se golește la sfârșitul fiecărei runde.

## Barem relevant pentru Gwent

### Bază — 150 p

| Componentă | Puncte |
| --- | ---: |
| **Cerințe comune** | **90** |
| Tabla — două jumătăți (4), zone pentru mâini (3), dreptunghiuri colorate după tip (2), simboluri geometrice (2), proprietățile cărților reprezentate geometric (5), reprezentarea pachetelor (4) | 20 |
| Drag & drop și plasare | 35 |
| Extragerea cărților | 15 |
| Organizarea automată în mână | 20 |
| **Implementarea Gwent** | **60** |
| Cele trei permanente | 3 × 5 |
| Cel puțin trei temporare la alegere | 3 × 5 |
| Efecte aplicate în fiecare tură (5), ordine deterministă (5), reducerea valorii temporarelor și distrugerea la zero (5) | 15 |
| Adversar | 5 |
| UI viață | 5 |
| Desfășurarea jocului | 5 |

### Avansate — 75 p

| Componentă | Puncte |
| --- | ---: |
| Împărțirea tablei pe lane-uri și plasarea corectă | 20 |
| Vreme specifică lane-ului | 5 |
| Medic și Momeală | 5 + 5 |
| Cele două temporare rămase din cerințele de bază | 2 × 5 |
| Alegerea liderului | 15 |
| Evidențierea liderului selectat | 5 |
| Sistemul de runde | 10 |

Exemplele de bonus Gwent sunt meniul de construire a unui pachet de cărți în locul unui pachet bonus (30 p) și algoritmul de alegere a cărții jucate de adversar în locul alegerii aleatoare (30 p). Baremul este orientativ. Asistenții pot acorda punctaj parțial pentru funcționalități incomplete sau pot scădea pentru hard coding, atât la cerințe, cât și la bonusuri.

## Implementare și predare

- Tema se implementează în OpenGL și C++. Enunțul recomandă frameworkul și Visual Studio. Ca structură posibilă, se poate crea un subfolder în `src/lab_m1` cu sursele și headerul temei, adăuga fișierele în Solution Explorer și include headerul în `lab_list.h`. Pentru o implementare POO, enunțul recomandă și fișiere suplimentare.
- Tema se încarcă pe Moodle. Pentru punctare, trebuie prezentată la laborator, într-una dintre sesiunile speciale anunțate.
- Arhiva trebuie în mod normal să includă toate resursele necesare pentru compilare și rulare. Înainte de arhivare, rulează **Clean Solution** în Visual Studio și șterge folderul ascuns `build/.vs`. Dacă arhiva rămâne peste limita de 50 MB, enunțul permite eliminarea `deps` sau `assets`, care pot fi adăugate la testare. Enunțul descurajează această opțiune deoarece versiunile bibliotecilor sau resurselor pot diferi.

### Regulamentul general EGC

- Rezolvă cerințele prin implementare proprie. Funcționalitățile standard ale laboratoarelor, bibliotecile și codul extern care rezolvă tema parțial sau integral nu pot servi drept soluție. Exemplele includ camera standard (`src/components/camera.h`) și clasa `Transform` (`src/components/transform.h`). Camera implementată de student în Laboratorul 5 este exceptată. Pentru cazuri incerte, întreabă pe forum.
- Încarcă tema fără executabile. Datele prezentărilor sunt anunțate la laborator și pe site. Poți prezenta cel mult două teme într-o sesiune.
- Regulamentul prevede 2–3 săptămâni de lucru și, după termen, o penalizare zilnică de `0,25 × (1,5 / 10)` puncte. Plafonul este 0,6 puncte, atins în 16 zile.
- Evaluarea urmărește cerințele enunțului, inclusiv pe cele fără punctaj explicit în barem. Bonusul presupune o bază completă și corectă. Asistentul apreciază calitatea și complexitatea, iar punctajele bonus nu se adună automat. Plafonul pe temă este 0,25 puncte.
- La prezentarea fizică se pun întrebări despre implementare. Imposibilitatea de a răspunde face ca lucrarea să fie considerată copiată. Copierea unei lucrări de laborator sau a unei teme duce la zero pe întreg laboratorul.

[Sursa regulilor generale](https://ocw.cs.pub.ro/courses/egc/teme/regulament)

## Clarificări oficiale de pe forum

Răspunsurile de mai jos provin de la echipa EGC de pe Moodle și se citesc împreună cu enunțul și regulamentul general.

- **31 octombrie 2026 · Eduard-Andrei Radu.** La Tema 1 este permisă folosirea camerei staționare existente. Studentul trebuie să implementeze și să compună singur matricile 2D de translație, rotație și scalare.
- **11 noiembrie 2026 · Alexandra-Diana Chiper.** Imaginile importate sunt permise și pot fi punctate ca bonus.
- **12 noiembrie 2026 · Alexandra-Diana Chiper.** În Gwent, cerința de împărțire animată se aplică la începutul jocului, când jucătorul primește cele zece cărți inițiale.
- **15 noiembrie 2026 · Alexandra-Diana Chiper.** Cerințele avansate pot fi punctate și după termenul de predare. Penalizarea obișnuită pentru întârziere se scade din punctajul obținut.
- **15 noiembrie 2026 · Alexandra-Diana Chiper.** Este permisă folosirea `gfxc::TextRenderer`, iar afișarea textului poate fi punctată ca bonus.

Întrebările despre anularea efectelor cărților în Gwent, momentul activării liderului și durata efectului lui rămân fără răspuns oficial în materialul furnizat. Alegerile de implementare ale proiectului sunt consemnate separat în [PROGRESS.md](../PROGRESS.md).
