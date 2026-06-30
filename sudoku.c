#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

typedef struct Hrac
{
    char *PID;
    char *Identita;
    char *Krajina;
    int RokNar;
    struct RieseniaHraca *riesenia;
    struct Hrac *dalsi;
} Hrac;

typedef struct RieseniaHraca
{
    char *SID;
    char NarHry;
    char *GID;
    char NarSut;
    int DatHry;
    int Trvanie;
    struct RieseniaHraca *dalsi;
} RieseniaHraca;

void v1(int *v1_aktivovane);
void v2(char **hraci, int *pocet_hracov, char **riesenia, int *pocet_rieseni, char **sudoku, int *pocet_sudoku);
void v3(Hrac **zaciatok, int *m_aktivovane, int *a_aktivovane);
void h();
void n(char **hraci, int *pocet_hracov, char **riesenia, int *pocet_rieseni, char **sudoku, int *pocet_sudoku, int *v1_aktivovane);
void q(char **riesenia, int *pocet_rieseni);
void w(char **riesenia, int *pocet_rieseni);
void e(char **sudoku, int *pocet_sudoku);

void v(int variacia, int *v1_aktivovane, char **hraci, int *pocet_hracov, char **riesenia, int *pocet_rieseni, char **sudoku, int *pocet_sudoku, int *m_aktivovane, Hrac **zaciatok, int *a_aktivovane)
{
    switch (variacia)
    {
    case 1:
        v1(v1_aktivovane);
        break;

    case 2:
        v2(hraci, pocet_hracov, riesenia, pocet_rieseni, sudoku, pocet_sudoku);
        break;

    case 3:
        v3(zaciatok, m_aktivovane, a_aktivovane);
        break;

    default:
        printf("Neplatna variacia.\n");
    }
}

void e(char **sudoku, int *pocet_sudoku)
{
    // kontrola ci su polia nacitane:
    if (*pocet_sudoku <= 0)
    {
        printf("E: Polia nie su vytvorene.\n");
        return;
    }

    char sid_hry[50];
    int x_cisel;

    printf("Zadaj SID hry a pocet cisel na vymazanie X (1-5):\n");

    // nacitanie SID a cisla X
    if (scanf("%8s %d", sid_hry, &x_cisel) != 2)
    {
        // cistenie buffera pre nevalidny vstup
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        printf("E: Nespravny vstup.\n");
        return;
    }

    // cistenie bufferu po uspesnom scanf
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    // validacia vstupu
    if (strncmp(sid_hry, "SID", 3) != 0 || strlen(sid_hry) != 8 || x_cisel < 1 || x_cisel > 5)
    {
        printf("E: Nespravny vstup.\n");
        return;
    }

    char *grid_ptr_na_data = NULL;
    int najdene = 0;

    // hladame sudoku s danym sid
    for (int i = 0; i < *pocet_sudoku; i++)
    {

        if (sudoku[i] == NULL)
            continue;

        char kopia[512];
        strcpy(kopia, sudoku[i]);
        kopia[strcspn(kopia, "\n\r")] = 0;

        char *sid_v_pole = strtok(kopia, "#");
        char *grid_kontrola = strtok(NULL, "#");

        if (sid_v_pole && strcmp(sid_v_pole, sid_hry) == 0)
        {
            if (grid_kontrola && strlen(grid_kontrola) == 81)
            {
                najdene = 1;

                grid_ptr_na_data = sudoku[i] + strlen(sid_hry) + 1;
            }
            break;
        }
    }

    if (!najdene)
    {
        printf("E: Nespravny vstup.\n");
        return;
    }

    char upravene_Sud[82];
    strncpy(upravene_Sud, grid_ptr_na_data, 81); // kopirovanie len 81 znakov
    upravene_Sud[81] = '\0';

    for (int r = 0; r < 9; r++)
    {
        int vymazane = 0;
        int pokusy = 0;

        while (vymazane < x_cisel && pokusy < 50)
        {
            pokusy++;
            // randomnme vymazanie v riadku
            int poz_v_riadku = rand() % 9;
            int poz_global = r * 9 + poz_v_riadku;

            // kontroluje, ci je bunka vymazana
            if (upravene_Sud[poz_global] != '0')
            {
                upravene_Sud[poz_global] = '0';
                vymazane++;
            }
        }
    }
    // zapis polia do subooru vystup_e.txt
    FILE *f = fopen("Vystup_E.txt", "w");
    if (!f)
    {
        printf("E: Neotvoreny txt subor.\n");
        return;
    }

    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            int idx = r * 9 + c;
            char ch = upravene_Sud[idx];

            fprintf(f, "|");

            if (ch == '0')
                fprintf(f, " ");
            else
                fprintf(f, "%c", ch);
        }
        // po kazdom cykle aby bol novy riadok
        fprintf(f, "|\n");
    }

    fclose(f);
    printf("E: Uspesne vytvoreny subor Vystup_E.txt\n");
}

void v1(int *v1_aktivovane)
{
    FILE *file1, *file2, *file3;
    char line[256];
    int file1_opened = 0;
    int file2_opened = 0;
    int file3_opened = 0;

    file1 = fopen("RegisterHracov.txt", "r");
    if (file1 != NULL)
    {
        file1_opened = 1;
        fclose(file1);
    }

    file2 = fopen("RegisterRieseni.txt", "r");
    if (file2 != NULL)
    {
        file2_opened = 1;
        fclose(file2);
    }

    file3 = fopen("Sudoku.txt", "r");
    if (file3 != NULL)
    {
        file3_opened = 1;
        fclose(file3);
    }

    if (file1_opened && file2_opened && file3_opened)
    {
        *v1_aktivovane = 1; // flag pre n
        file1 = fopen("RegisterHracov.txt", "r");
        while (fgets(line, sizeof(line), file1) != NULL)
        {
            line[strcspn(line, "\n")] = 0;

            char *identifikator = strtok(line, "#");
            char *meno_a_prezvisko = strtok(NULL, "#");
            char *krajina = strtok(NULL, "#");
            char *rok = strtok(NULL, "#");

            if (identifikator && meno_a_prezvisko && krajina && rok)
            {
                printf("Identifikator: %s\n", identifikator);
                printf("Meno a priezvisko: %s\n", meno_a_prezvisko);
                printf("Krajina: %s\n", krajina);
                printf("Rok: %s\n", rok);
                printf("Vzorka:\n");

                file2 = fopen("RegisterRieseni.txt", "r");
                char game_line[256];
                int game_count = 0;

                while (fgets(game_line, sizeof(game_line), file2) != NULL && game_count < 10)
                {
                    game_line[strcspn(game_line, "\n")] = 0;
                    char game_copy[256];
                    strcpy(game_copy, game_line);
                    char *game_id = strtok(game_copy, "#");
                    char *player_id = strtok(NULL, "#");
                    char *sample_id = strtok(NULL, "#");

                    if (player_id != NULL && strcmp(player_id, identifikator) == 0)
                    {
                        printf("\t%s\n", game_line);
                        game_count++;
                    }
                }
                fclose(file2);
                printf("\n");
            }
        }
        fclose(file1);
    }
    else
    {
        printf("V1: Neotvorene txt subory.\n");
    }
}

void v2(char **hraci, int *pocet_hracov, char **riesenia, int *pocet_rieseni, char **sudoku, int *pocet_sudoku)
{
    if (*pocet_hracov == 0 || *pocet_rieseni == 0)
    {
        printf("V2: Nenaplnene polia.\n");
        return;
    }
    for (int i = 0; i < *pocet_hracov; i++)
    {
        char pomocka[512];
        strcpy(pomocka, hraci[i]); // strtok pokazi retazec, cize vytvorime pomocku a skopirujeme tam

        char *identifikator = strtok(pomocka, "#");
        char *meno = strtok(NULL, "#");
        char *krajina = strtok(NULL, "#");
        char *rok = strtok(NULL, "#");

        if (identifikator == NULL || meno == NULL || krajina == NULL || rok == NULL)
        {
            continue;
        }

        printf("PID: %s / %s / %s\nIdentita: %s\n", identifikator, rok, krajina, meno);
        printf("Vysledok:\n");

        int game_count = 0; // v podmienkach je ukazane ze je mozne max 10 hier

        for (int j = 0; j < *pocet_rieseni && game_count < 10; j++)
        {
            char pomocka2[512];
            strcpy(pomocka2, riesenia[j]);
            char *gid = strtok(pomocka2, "#");
            char *pid = strtok(NULL, "#");
            if (pid != NULL && identifikator != NULL && strcmp(pid, identifikator) == 0)
            {
                char pomocka_vypis[512]; // zase pomocka
                strcpy(pomocka_vypis, riesenia[j]);
                // rozdelenie na porovnanie
                gid = strtok(pomocka_vypis, "#");
                pid = strtok(NULL, "#");
                char *sid = strtok(NULL, "#");
                char *datum = strtok(NULL, "#");
                char *minuty_str = strtok(NULL, "#");
                char *sekundy_str = strtok(NULL, "#");

                // hladame udaje o narocnosti hry
                char narocnost_sutaze = (gid != NULL && strlen(gid) > 3) ? gid[3] : ' '; // napriklad, GIDa125 = a -> narocnost sutaze
                // SIDa0001 = a -> narocnost hry
                char narocnost_hry = (sid != NULL && strlen(sid) > 3) ? sid[3] : ' ';

                // vypocitame cas v sekundach
                int minuty = minuty_str ? atoi(minuty_str) : 0;
                int sekundy = sekundy_str ? atoi(sekundy_str) : 0;
                int trvanie_sekundy = minuty * 60 + sekundy;

                // gid/ pid/sid/datum/narocnost sutaze/narocnost hry/vseobecny cas
                printf("\t%s / %s / %s / %s / %c / %c / %d\n",
                       gid ? gid : "", // ternarne operatory ? - if, : - else
                       pid ? pid : "",
                       sid ? sid : "",
                       datum ? datum : "",
                       narocnost_sutaze,
                       narocnost_hry,
                       trvanie_sekundy);

                game_count++;
            }
        }
    }
}

void v3(Hrac **zaciatok, int *m_aktivovane, int *a_aktivovane)
{
    if (*m_aktivovane == 0 && *a_aktivovane == 0)
    { // zase som tu pouzil flag podobne ako pre funkciu n
        printf("V3: Neotvoreny subor.\n");
        return;
    }

    Hrac *aktualny = *zaciatok;

    while (aktualny != NULL)
    {
        printf("PID: %s\n", aktualny->PID);
        printf("Identita: %s\n", aktualny->Identita);
        printf("Krajina: %s\n", aktualny->Krajina);
        printf("RokNar: %d\n", aktualny->RokNar);
        printf("Vysledky:\n");

        RieseniaHraca *riesenia = aktualny->riesenia;
        while (riesenia != NULL)
        {
            printf("\t%s / %c / %s / %c / %d / %d\n", riesenia->SID, riesenia->NarHry, riesenia->GID, riesenia->NarSut, riesenia->DatHry, riesenia->Trvanie);
            riesenia = riesenia->dalsi;
        }
        printf("\n");
        aktualny = aktualny->dalsi;
    }
}

void h()
{
    FILE *file2, *file3;
    char idhry[50];
    char line[256];
    int found_in_sudoku = 0;
    int found_games = 0;

    printf("Zadajte id hry: ");
    scanf("%49s", idhry);

    file2 = fopen("RegisterRieseni.txt", "r");
    file3 = fopen("Sudoku.txt", "r");

    if (file2 == NULL || file3 == NULL)
    {
        printf("H: Neotvoreny txt subor\n");
        if (file2)
            fclose(file2);
        if (file3)
            fclose(file3);
        return;
    }

    while (fgets(line, sizeof(line), file3) != NULL)
    {
        if (strstr(line, idhry) != NULL)
        {
            found_in_sudoku = 1;
            break;
        }
    }
    fclose(file3);

    if (!found_in_sudoku)
    {
        printf("H: Nespravny vstup\n");
        fclose(file2);
        return;
    }

    FILE *vystup_h = fopen("Vystup_H.txt", "w");
    if (vystup_h == NULL)
    {
        printf("H: Neotvoreny txt subor\n");
        fclose(file2);
        return;
    }

    while (fgets(line, sizeof(line), file2) != NULL)
    {
        if (strstr(line, idhry) != NULL)
        {
            fprintf(vystup_h, "%s", line);
            found_games = 1;
        }
    }

    fclose(file2);
    fclose(vystup_h);

    if (found_games)
    {
        printf("H: Uspesne vytvoreny subor Vystup_H.txt\n");
    }
    else
    {
        printf("H: Neotvoreny txt subor\n");
    }
}

void w(char **riesenia, int *pocet_rieseni)
{
    // kontroluejeme vytvaranie poli
    if (*pocet_rieseni == 0)
    {
        printf("W: Polia nie su vytvorene.\n");
        return;
    }

    char pid_hraca[50];
    int pocet_vymazanych = 0;

    if (scanf("%49s", pid_hraca) != 1)
    {
        printf("W: Nespravny vstup PID\n");
        while (getchar() != '\n' && getchar() != EOF)
            ;
        return;
    }
    while (getchar() != '\n' && getchar() != EOF)
        ;

    int i = 0;
    while (i < *pocet_rieseni)
    {
        char kopia[512];
        strcpy(kopia, riesenia[i]);

        char *gid = strtok(kopia, "#");
        char *pid = strtok(NULL, "#");

        // porovnavame s pid
        if (pid != NULL && strcmp(pid, pid_hraca) == 0)
        {
            free(riesenia[i]);
            for (int j = i; j < *pocet_rieseni - 1; j++)
            {
                riesenia[j] = riesenia[j + 1];
            }
            (*pocet_rieseni)--;
            pocet_vymazanych++;
        }
        else
        {
            i++;
        }
    }

    printf("W: Vymazalo sa : %d zaznamov !\n", pocet_vymazanych);
}

void n(char **hraci, int *pocet_hracov, char **riesenia, int *pocet_rieseni, char **sudoku, int *pocet_sudoku, int *v1_aktivovane)
{
    if (*v1_aktivovane == 0)
    {
        printf("N: Neotvoreny subor.\n");
        return;
    }
    // uvolnime pamat pred nacytanim novych dat
    for (int i = 0; i < *pocet_hracov; i++)
    {
        if (hraci[i] != NULL)
        {
            free(hraci[i]);
        }
    }
    for (int i = 0; i < *pocet_rieseni; i++)
    {
        if (riesenia[i] != NULL)
        {
            free(riesenia[i]);
        }
    }
    for (int i = 0; i < *pocet_sudoku; i++)
    {
        if (sudoku[i] != NULL)
        {
            free(sudoku[i]);
        }
    }
    FILE *file1 = fopen("RegisterHracov.txt", "r"); // praca s prvym suborom
    if (file1 == NULL)
    {
        printf("N: Neotvoreny subor.\n");
        return;
    }
    char buffer[512];  // buffer vytvoreny na citanie riadkov z prveho suboru
    *pocet_hracov = 0; // nastavil som pocet hracov na 0 pred citanim
    while (fgets(buffer, 512, file1) != NULL)
    { // pocitanie riadkov v subore
        (*pocet_hracov)++;
        if (*pocet_hracov >= 1000)
        { // ochrana proti prepolneniu pola
            break;
        }
    }
    rewind(file1); // navrat na zaciatok suboru pre cykla for

    for (int i = 0; i < *pocet_hracov; i++)
    { // vytvaranie cyklu na citania a ulozenie retazcov do pola hraci.
        fgets(buffer, 512, file1);
        buffer[strcspn(buffer, "\n")] = 0;
        hraci[i] = (char *)malloc((strlen(buffer) + 1) * sizeof(char)); // alokacia pamate pre kazdeho hraca. +1 pre \0, ktory sme dostali z retazca predtym namiesto \n.
        strcpy(hraci[i], buffer);                                       // kopirujem retazec do pola
    }
    fclose(file1);
    // analogicky aj pre druhy subor
    FILE *file2 = fopen("RegisterRieseni.txt", "r");
    if (file2 == NULL)
    {
        printf("N: Neotvoreny subor.\n");
        return;
    }
    *pocet_rieseni = 0;
    while (fgets(buffer, 512, file2) != NULL)
    {
        (*pocet_rieseni)++;
    }
    rewind(file2);
    for (int i = 0; i < *pocet_rieseni; i++)
    {
        fgets(buffer, 512, file2);
        buffer[strcspn(buffer, "\n")] = 0;
        riesenia[i] = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
        strcpy(riesenia[i], buffer);
    }
    fclose(file2);
    // pre treti subor uz bude inac, pretoze v file sudoku.txt udaje su v roznych riadkoch. Lahsim riesenim bolo by posunut druhy riadok na prvy, aby cast po SID bola celkovita, ale mame, co mame
    FILE *file3 = fopen("Sudoku.txt", "r");
    if (file3 == NULL)
    {
        printf("N: Neotvoreny subor.\n");
        return;
    }

    *pocet_sudoku = 0;
    char line[512];

    while (1)
    {
        // nacitaj riadok, ignoruj prazdne riadky
        if (fgets(line, sizeof(line), file3) == NULL)
            break;
        // odstranenie CR a LF
        line[strcspn(line, "\r\n")] = 0;
        // skip prazdne riadky
        if (line[0] == '\0')
            continue;

        // hladame '#'
        char *hash = strchr(line, '#');
        if (hash == NULL)
        {
            // neocakavany format - preskocit riadok
            continue;
        }

        // SID je cast pred prvym '#'
        size_t sid_len = (size_t)(hash - line);
        if (sid_len == 0 || sid_len >= 50)
        {
            // chybny SID - preskocit
            continue;
        }

        char sid_tmp[64];
        strncpy(sid_tmp, line, sid_len);
        sid_tmp[sid_len] = '\0';

        // zaciname skladat GRID: vezmi co je za '#', vyber len cisla
        char grid_buf[200]; // bude obsahovat len cifry
        grid_buf[0] = '\0';
        char *p = hash + 1;

        // pridaj cifry z aktualneho riadku po '#'
        for (; *p != '\0' && (int)strlen(grid_buf) < 81; p++)
        {
            if (*p >= '0' && *p <= '9')
            {
                size_t gl = strlen(grid_buf);
                grid_buf[gl] = *p;
                grid_buf[gl + 1] = '\0';
            }
        }

        // ak sme este nenasbinali 81 cisel, citame dalsie riadky dokym nie su
        while ((int)strlen(grid_buf) < 81)
        {
            if (fgets(line, sizeof(line), file3) == NULL)
            {
                // nedostatok dat -> chyba formatu
                printf("N: Chyba v Sudoku.txt - chyba druheho riadku.\n");
                fclose(file3);
                return;
            }
            line[strcspn(line, "\r\n")] = 0;
            // z kazdeho dalsieho riadku pridavame len cifry
            p = line;
            for (; *p != '\0' && (int)strlen(grid_buf) < 81; p++)
            {
                if (*p >= '0' && *p <= '9')
                {
                    size_t gl = strlen(grid_buf);
                    grid_buf[gl] = *p;
                    grid_buf[gl + 1] = '\0';
                }
            }
        }

        // teraz mame presne 81 cisel v grid_buf (alebo viac - berieme prve 81)
        grid_buf[81] = '\0';

        // vytvorime finalny zaznam
        size_t rec_len = sid_len + 1 + 81 + 1 + 1; // SID+'#'+81+'#'+'\0'
        sudoku[*pocet_sudoku] = (char *)malloc(rec_len);
        if (sudoku[*pocet_sudoku] == NULL)
        {
            // pametova chyba
            printf("N: Chyba alokacie pamate.\n");
            fclose(file3);
            return;
        }

        // poskladame retazec
        strcpy(sudoku[*pocet_sudoku], sid_tmp);
        strcat(sudoku[*pocet_sudoku], "#");
        strncat(sudoku[*pocet_sudoku], grid_buf, 81);
        strcat(sudoku[*pocet_sudoku], "#"); // zachovame trailing '#', ak ho ocakavas

        (*pocet_sudoku)++;

        // pokracujeme v cykle - dalsi zaznam (nasledujuci riadok po tom, co sme precitali)
    }

    fclose(file3);
    printf("funkcia n prebiehla uspesne!\n"); // lepsie pre uzivatela
}

void q(char **riesenia, int *pocet_rieseni)
{
    if (*pocet_rieseni <= 0) // validacia na n
    {
        printf("Q: Polia nie su vytvorene.\n");
        return;
    }

    int pozicia;
    char gid[50], pid[50], sid[50];
    int datum, minuty, sekundy;
    int ok;
    char novy_zaznam[256];

    // Citame poziciu y
    if (scanf("%d", &pozicia) != 1)
    {
        while (getchar() != '\n' && getchar() != EOF)
            ;
        printf("Q: Nespravny vstup.\n");
        return;
    }
    // Cistim buffer po uspesnom scanf, aby mi necistil enter v dalsom fgets.
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    // nacitanie GID s validaciou
    ok = 0;
    while (!ok)
    {
        if (fgets(gid, 50, stdin) == NULL)
        {
            printf("Q: Nespravny format vstupu, koncim.\n");
            return;
        }
        gid[strcspn(gid, "\n\r")] = 0; // Odpalime \n a \r (pre istotu)

        // Kontrola formatu: 7 znakov, GID, male pismeno (a-z), 3 cisla.
        if (strlen(gid) == 7 &&
            gid[0] == 'G' && gid[1] == 'I' && gid[2] == 'D' &&
            (gid[3] >= 'a' && gid[3] <= 'z'))
        {
            ok = 1; // Zatial OK
            for (int i = 4; i < 7; i++)
            {
                if (gid[i] < '0' || gid[i] > '9')
                {
                    ok = 0; // Nie je cislo, znova
                    break;
                }
            }
        }
        if (!ok)
        {
            printf("Q: Nespravny format vstupu, zadaj znova:\n");
        }
    }

    // Nacitanie PID s validaciou (PIDxNNNNN, 9 znakov)
    ok = 0;
    while (!ok)
    {
        if (fgets(pid, 50, stdin) == NULL)
        {
            printf("Q: Nespravny format vstupu, koncim.\n");
            return;
        }
        pid[strcspn(pid, "\n\r")] = 0;

        // Kontrola formatu: 9 znakov, PID, male/VELKE pismeno, 5 cisel.
        if (strlen(pid) == 9 &&
            pid[0] == 'P' && pid[1] == 'I' && pid[2] == 'D' &&
            ((pid[3] >= 'a' && pid[3] <= 'z') || (pid[3] >= 'A' && pid[3] <= 'Z')))
        {
            ok = 1;
            for (int i = 4; i < 9; i++)
            {
                if (pid[i] < '0' || pid[i] > '9')
                {
                    ok = 0;
                    break;
                }
            }
        }
        if (!ok)
        {
            printf("Q: Nespravny format vstupu, zadaj znova:\n");
        }
    }

    // nacitanie SID s validaciou (SIDxNNNN, 8 znakov)
    ok = 0;
    while (!ok)
    {
        printf("Zadaj SID (format SIDxNNNN):\n");
        if (fgets(sid, 50, stdin) == NULL)
        {
            printf("Q: Nespravny format vstupu, koncim.\n");
            return;
        }
        sid[strcspn(sid, "\n\r")] = 0;

        // Kontrola formatu: 8 znakov, SID, male/VELKE pismeno, 4 cisla.
        if (strlen(sid) == 8 &&
            sid[0] == 'S' && sid[1] == 'I' && sid[2] == 'D' &&
            ((sid[3] >= 'a' && sid[3] <= 'z') || (sid[3] >= 'A' && sid[3] <= 'Z')))
        {
            ok = 1;
            for (int i = 4; i < 8; i++)
            {
                if (sid[i] < '0' || sid[i] > '9')
                {
                    ok = 0;
                    break;
                }
            }
        }
        if (!ok)
        {
            printf("Q: Nespravny format vstupu, zadaj znova:\n");
        }
    }

    // Nacitanie datumu, minut a sekund (uz bez opakovania)
    printf("Zadaj datum (RRRRMMDD), minuty, sekundy:\n");
    if (scanf("%d %d %d", &datum, &minuty, &sekundy) != 3)
    {
        while (getchar() != '\n' && getchar() != EOF)
            ;
        printf("Q: Nespravny format vstupu, koncim.\n");
        return;
    }
    // Zase cistim buffer po scanf
    while (getchar() != '\n' && getchar() != EOF)
        ;

    // Rozdelime datum na rok/mesiac/den (pre lepsi format v zazname)
    int rok = datum / 10000;
    int mesiac = (datum / 100) % 100;
    int den = datum % 100;

    // Skladanie noveho zaznamu do jedneho stringu, s HASHTAGMI a formatovanim datumu!
    sprintf(novy_zaznam, "%s#%s#%s#%04d%02d%02d#%d#%d#",
            gid, pid, sid, rok, mesiac, den, minuty, sekundy);

    // Kam to vlozime?
    int kde = (pozicia > *pocet_rieseni) ? *pocet_rieseni : pozicia - 1;

    // Musime posunut vsetky existujuce zaznamy od konca po poziciu vkladania
    for (int i = *pocet_rieseni; i > kde; i--)
    {
        riesenia[i] = riesenia[i - 1];
    }

    // Alokacia pamate pre novy zaznam a kopirovanie
    riesenia[kde] = (char *)malloc((strlen(novy_zaznam) + 1) * sizeof(char));
    if (riesenia[kde] == NULL)
    {
        printf("Q: Chyba alokacie pamate. Koncim.\n");
        return;
    }
    strcpy(riesenia[kde], novy_zaznam);

    (*pocet_rieseni)++;

    // Potvrdenie pre uzivatela(aj pre mna, aby bol som pokojny ;) )
    printf("Q: Uspesne pridany zaznam na poziciu %d.\n", kde + 1);
}

void m(Hrac **zaciatok, int *v1_aktivovane, int *m_aktivovane)
{
    if (*v1_aktivovane == 0) /*Ak aspoň jeden zo súborov nie je otvorený (tj. ešte nebol vykonaný príkaz‘v1’), táto voľba nič nezmení a vypíše správu „M: Neotvoreny subor.“ ukončenú znakom konca riadku a program pokračuje v načítavaní ďalších príkazov.*/
    {
        printf("M: Neotvoreny subor.\n");
        return;
    }

    if (*zaciatok != NULL)
    {
        Hrac *aktualny = *zaciatok;
        while (aktualny != NULL)
        {
            Hrac *dalsi_hrac = aktualny->dalsi;
            RieseniaHraca *aktualne_riesenie = aktualny->riesenia;
            while (aktualne_riesenie != NULL)
            {
                RieseniaHraca *dalsie_riesenie = aktualne_riesenie->dalsi;
                free(aktualne_riesenie->GID);
                free(aktualne_riesenie->SID);
                free(aktualne_riesenie);
                aktualne_riesenie = dalsie_riesenie;
            }
            free(aktualny->PID);
            free(aktualny->Identita);
            free(aktualny->Krajina);
            free(aktualny);
            aktualny = dalsi_hrac;
        }
    }
    *zaciatok = NULL;
    FILE *file1 = fopen("RegisterHracov.txt", "r");
    FILE *file2 = fopen("RegisterRieseni.txt", "r");
    if (file1 == NULL || file2 == NULL)
    {
        printf("M: Neotvoreny subor.\n");
        if (file1)
            fclose(file1);
        if (file2)
            fclose(file2);
        return;
    }
    char line[256];
    int pocet_zaznamov = 0;
    Hrac *posledny_hrac = NULL;

    while (fgets(line, sizeof(line), file1) != NULL)
    {
        line[strcspn(line, "\n\r")] = 0;
        char pomocka[512];
        strcpy(pomocka, line);

        char *pid = strtok(pomocka, "#");
        char *identita = strtok(NULL, "#");
        char *krajina = strtok(NULL, "#");
        char *rok = strtok(NULL, "#");

        if (pid == NULL || identita == NULL || krajina == NULL || rok == NULL) // ak nam stane ze nemame ziadne udaje v jednom s tych riadkov
        {
            continue;
        }

        Hrac *novy_hrac = (Hrac *)malloc(sizeof(Hrac));
        if (novy_hrac == NULL)
        {
            printf("M: Chyba alokacie pamate.\n");
            fclose(file1);
            fclose(file2);
            return;
        }
        novy_hrac->PID = (char *)malloc((strlen(pid) + 1) * sizeof(char));
        novy_hrac->Identita = (char *)malloc((strlen(identita) + 1) * sizeof(char));
        novy_hrac->Krajina = (char *)malloc((strlen(krajina) + 1) * sizeof(char));

        strcpy(novy_hrac->PID, pid);
        strcpy(novy_hrac->Identita, identita);
        strcpy(novy_hrac->Krajina, krajina);

        novy_hrac->RokNar = atoi(rok);
        novy_hrac->riesenia = NULL;
        novy_hrac->dalsi = NULL;

        if (*zaciatok == NULL)
        {
            *zaciatok = novy_hrac;
            posledny_hrac = novy_hrac;
        }
        else
        {
            posledny_hrac->dalsi = novy_hrac;
            posledny_hrac = novy_hrac;
        }
        pocet_zaznamov++;
    }
    fclose(file1);

    while (fgets(line, sizeof(line), file2) != NULL)
    {
        line[strcspn(line, "\n\r")] = 0;
        char pomockaprefile2[512];
        strcpy(pomockaprefile2, line);

        char *gid = strtok(pomockaprefile2, "#");
        char *pid = strtok(NULL, "#");
        char *sid = strtok(NULL, "#");
        char *datum = strtok(NULL, "#");
        char *minutyrozd = strtok(NULL, "#");
        char *sekundyrozd = strtok(NULL, "#");

        if (gid == NULL || pid == NULL || sid == NULL || datum == NULL || minutyrozd == NULL || sekundyrozd == NULL)
        {
            continue;
        }

        Hrac *aktualny_hrac = *zaciatok;

        while (aktualny_hrac != NULL)
        {
            if (strcmp(aktualny_hrac->PID, pid) == 0)
            {
                RieseniaHraca *nove_riesenie = (RieseniaHraca *)malloc(sizeof(RieseniaHraca));
                if (nove_riesenie == NULL)
                {
                    printf("M: Chyba alokacie pamate.\n");
                    fclose(file2);
                    return;
                }

                nove_riesenie->GID = (char *)malloc((strlen(gid) + 1) * sizeof(char));
                nove_riesenie->SID = (char *)malloc((strlen(sid) + 1) * sizeof(char));
                strcpy(nove_riesenie->GID, gid);
                strcpy(nove_riesenie->SID, sid);

                nove_riesenie->NarHry = (strlen(sid) > 3) ? sid[3] : ' ';
                nove_riesenie->NarSut = (strlen(gid) > 3) ? gid[3] : ' ';

                nove_riesenie->DatHry = atoi(datum);

                int minuty = atoi(minutyrozd);
                int sekundy = atoi(sekundyrozd);
                nove_riesenie->Trvanie = minuty * 60 + sekundy;

                nove_riesenie->dalsi = aktualny_hrac->riesenia;
                aktualny_hrac->riesenia = nove_riesenie;
                break;
            }
            aktualny_hrac = aktualny_hrac->dalsi;
        }
    }
    fclose(file2);
    *m_aktivovane = 1; // pre v3
    printf("M: Nacitalo sa %d zaznamov.\n", pocet_zaznamov);
}

void d(Hrac **zaciatok, int *m_aktivovane)
{
    if (*m_aktivovane == 0)
    {
        return;
    }

    Hrac *aktualny = *zaciatok;

    while (aktualny != NULL)
    {
        if (aktualny->riesenia != NULL)
        {
            RieseniaHraca *sortyrovane = NULL;
            RieseniaHraca *current = aktualny->riesenia;
            while (current != NULL)
            {
                RieseniaHraca *next = current->dalsi;

                if (sortyrovane == NULL || sortyrovane->Trvanie >= current->Trvanie)
                {
                    current->dalsi = sortyrovane;
                    sortyrovane = current;
                }
                else
                {
                    RieseniaHraca *castkove = sortyrovane;

                    while (castkove->dalsi != NULL && castkove->dalsi->Trvanie < current->Trvanie)
                    {
                        castkove = castkove->dalsi;
                    }
                    current->dalsi = castkove->dalsi;
                    castkove->dalsi = current;
                }
                current = next;
            }
            aktualny->riesenia = sortyrovane;
        }
        aktualny = aktualny->dalsi;
    }
}
// vo funkcii k practicky som skopiroval kod z predbeznej verzie vo funkcii main na cistenie dynamickych poli a z funkcii m uvolnenie spajanych zoznamov, a pridal zatvaranie fileov
void k(char **hraci, int *pocet_hracov, char **riesenia, int *pocet_rieseni, char **sudoku, int *pocet_sudoku, Hrac **zoznam_hracov)
{
    int i;
    for (i = 0; i < *pocet_hracov; i++)
    {
        if (hraci[i] != NULL)
            free(hraci[i]);
    }
    for (i = 0; i < *pocet_rieseni; i++)
    {
        if (riesenia[i] != NULL)
            free(riesenia[i]);
    }
    for (i = 0; i < *pocet_sudoku; i++)
    {
        if (sudoku[i] != NULL)
            free(sudoku[i]);
    }
    if (*zoznam_hracov != NULL)
    {
        Hrac *aktualny = *zoznam_hracov;
        while (aktualny != NULL)
        {
            Hrac *dalsi_hrac = aktualny->dalsi;
            RieseniaHraca *aktualne_riesenie = aktualny->riesenia;
            while (aktualne_riesenie != NULL)
            {
                RieseniaHraca *dalsie_riesenie = aktualne_riesenie->dalsi;
                free(aktualne_riesenie->GID);
                free(aktualne_riesenie->SID);
                free(aktualne_riesenie);
                aktualne_riesenie = dalsie_riesenie;
            }
            free(aktualny->PID);
            free(aktualny->Identita);
            free(aktualny->Krajina);
            free(aktualny);
            aktualny = dalsi_hrac;
        }
    }
    fcloseall();
}

void s(Hrac **zaciatok, int *m_aktivovane)
{
    if (*m_aktivovane == 0)
    {
        printf("S: Spajany zoznam nie je vytvoreny.\n");
        return;
    }

    char gid_sut[50];
    int pocet_vymazanych_zaznamov = 0;

    if (scanf("%49s", gid_sut) != 1)
    {
        // v zadani neukazane, ci mame nieco vypisat pri nespravnom vstupe
        while (getchar() != '\n' && getchar() != EOF)
            ;
        return;
    }
    while (getchar() != '\n' && getchar() != EOF)
        ;

    Hrac *aktualny_hrac = *zaciatok;

    while (aktualny_hrac != NULL)
    {
        RieseniaHraca *predosle_ries = NULL;
        RieseniaHraca *aktualne_riesenie = aktualny_hrac->riesenia;
        while (aktualne_riesenie != NULL)
        {
            if (strcmp(aktualne_riesenie->GID, gid_sut) == 0)
            {
                RieseniaHraca *riesenie_na_vymazanie = aktualne_riesenie;

                if (predosle_ries == NULL)
                {
                    aktualny_hrac->riesenia = aktualne_riesenie->dalsi;
                }
                else
                {
                    predosle_ries->dalsi = aktualne_riesenie->dalsi;
                }

                aktualne_riesenie = aktualne_riesenie->dalsi;

                free(riesenie_na_vymazanie->GID);
                free(riesenie_na_vymazanie->SID);
                free(riesenie_na_vymazanie);

                pocet_vymazanych_zaznamov++;
            }
            else
            {
                predosle_ries = aktualne_riesenie;
                aktualne_riesenie = aktualne_riesenie->dalsi;
            }
        }
        aktualny_hrac = aktualny_hrac->dalsi;    
    }
    printf("S: Vymazalo sa %d zaznamov !\n", pocet_vymazanych_zaznamov);
}

void a(Hrac **zaciatok, int *a_aktivovane)
{
    char identita[256], krajina[256]; // robim tieto premenne na preverovanie duplikacii
    int roknar;

    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    if (fgets(identita, sizeof(identita), stdin) == NULL)
        return;
    identita[strcspn(identita, "\n")] = '\0';

    if (fgets(krajina, sizeof(krajina), stdin) == NULL)
        return;
    krajina[strcspn(krajina, "\n")] = '\0';

    if (scanf("%d", &roknar) != 1)
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        return;
    }
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    Hrac *pomocka = *zaciatok;
    while (pomocka != NULL)
    {
        if (strcmp(pomocka->Identita, identita) == 0 && pomocka->RokNar == roknar)
        {
            printf("A: Duplicita zaznamu.");
            return;
        }
        pomocka = pomocka->dalsi;
    }

    int max_cislo = 0; // vytvoril som premennu na nachadzanie maximalnej hodnoty po pid aby potom ku nej pridat jednotku
    pomocka = *zaciatok;
    while (pomocka != NULL)
    {
        if (pomocka->PID != NULL && strlen(pomocka->PID) >= 9) // robim preverovanie,pretoze preverovanie bude ku presnej struktire PIDx0000n(n je prirodzene)
        {
            if (pomocka->PID[3] == 'a') // typicke preverovanie na max cislo. robim to aby nabuduce k tomu to pridat +1
            {
                int cislo = atoi(pomocka->PID + 4);
                if (cislo > max_cislo)
                {
                    max_cislo = cislo;
                }
            }
        }
        pomocka = pomocka->dalsi;
    }

    char novy_pid[10];

    sprintf(novy_pid, "PIDa%05d", max_cislo + 1); // predpokladam ze pocet hracov bude menej ako 99999

    // alokujem pamat pre noveho hraca
    Hrac *novy_hrac = (Hrac *)malloc(sizeof(Hrac));

    if (novy_hrac == NULL)
    {
        printf("A: Chyba alokacie pamate.\n");
        return;
    }

    novy_hrac->PID = (char *)malloc((strlen(novy_pid) + 1) * sizeof(char));
    novy_hrac->Identita = (char *)malloc((strlen(identita) + 1) * sizeof(char));
    novy_hrac->Krajina = (char *)malloc((strlen(krajina) + 1) * sizeof(char));

    if (!novy_hrac->PID || !novy_hrac->Identita || !novy_hrac->Krajina)
    {
        printf("A: chyba alokacie pamate");
        free(novy_hrac->PID);
        free(novy_hrac->Identita);
        free(novy_hrac->Krajina);
        free(novy_hrac);
        return;
    }

    strcpy(novy_hrac->PID, novy_pid);
    strcpy(novy_hrac->Identita, identita);
    strcpy(novy_hrac->Krajina, krajina);
    novy_hrac->RokNar = roknar;
    novy_hrac->riesenia = NULL;
    novy_hrac->dalsi = NULL;

    if (*zaciatok == NULL) // tu urobim rozhodnutie ci pridam toho hraca na zaciatok alebo na koniec
    {
        *zaciatok = novy_hrac;
        printf("A: Uspesne pridany zaznam na poziciu 1.\n");
    }
    else
    {
        Hrac *aktualny = *zaciatok; // urobim premennu pre while, pretoze chcem prejst od zaciatku az na koncie
        int pozicia = 1;            // pre vypis
        while (aktualny->dalsi != NULL)
        {
            aktualny = aktualny->dalsi;
            pozicia++;
        }

        novy_hrac->dalsi = NULL;
        aktualny->dalsi = novy_hrac;
        printf("A: Uspesne pridany zaznam na poziciu %d.\n", pozicia + 1);
    }
    *a_aktivovane = 1;
}

int main()
{
    char *hraci[1000];
    char *riesenia[5000];
    char *sudoku[1000];
    int pocet_hracov = 0;
    int pocet_rieseni = 0;
    int pocet_sudoku = 0;
    int v1_aktivovane = 0;
    int m_aktivovane = 0; // flag pre preverovanie v3
    int a_aktivovane = 0;
    Hrac *zoznam_hracov = NULL;
    int i;
    srand((unsigned int)time(NULL));
    char funkcia;
    int variacia;

    while (1)
    {
        scanf(" %c", &funkcia);
        if (funkcia == 'k')
        {
            k(hraci, &pocet_hracov, riesenia, &pocet_rieseni, sudoku, &pocet_sudoku, &zoznam_hracov);
            break;
        }
        else if (funkcia == 'v')
        {
            if (scanf("%d", &variacia) != 1)
            {
                int c;
                while ((c = getchar()) != '\n' && c != EOF)
                    ;
                continue;
            }
            v(variacia, &v1_aktivovane, hraci, &pocet_hracov, riesenia, &pocet_rieseni, sudoku, &pocet_sudoku, &m_aktivovane, &zoznam_hracov, &a_aktivovane);
        }

        else if (funkcia == 'n')
        {
            n(hraci, &pocet_hracov, riesenia, &pocet_rieseni, sudoku, &pocet_sudoku, &v1_aktivovane);
        }
        else if (funkcia == 'h')
        {
            h();
        }
        else if (funkcia == 'q')
        {
            q(riesenia, &pocet_rieseni);
        }
        else if (funkcia == 'w')
        {
            w(riesenia, &pocet_rieseni);
        }
        else if (funkcia == 'e')
        {
            e(sudoku, &pocet_sudoku);
        }
        else if (funkcia == 'm')
        {
            m(&zoznam_hracov, &v1_aktivovane, &m_aktivovane);
        }
        else if (funkcia == 'd')
        {
            d(&zoznam_hracov, &m_aktivovane);
        }
        else if (funkcia == 's')
        {
            s(&zoznam_hracov, &m_aktivovane);
        }
        else if (funkcia == 'a')
        {
            a(&zoznam_hracov, &a_aktivovane);
        }
        else
        {
            printf("Neznamy prikaz\n");
        }
    }

    return 0;
}