# Programmation système ENSEA in the shell : comptes rendus de TP


## Sommaire
- [ TP1 - Réalisation d'un shell](#tp1--Réalisation-d'un-shell)
- [ TP2- Shell la suite ](#tP2--Shell-la-suite)
---
### Objectifs 

- Réaliser un micro shell enseah, affichant les codes de sortie et les temps d’exécution
des programmes lancés. 
- Le shell est un programme qui attend que l'utilisateur tape une commande, l'exécute, puis attend la suivante.


## TP1 - Réalisation d'un shell

Fonctions utilisées : 
- `strnlen` calcule la longueur sans dépasser la limite donnée.
- `write (int fd , void * buf , size_t count)` écrit jusqu'à count octets dans le fichier associé au descripteur fd depuis le tampon pointé par buf.
- `read (int fd , void * buf , size_t count)` lit jusqu'à count octets depuis le descripteur de fichier fd dans le tampon pointé par buf 
- `fork()` crée une copie du processus parent 
- `execl(const char *path, const char *arg, NUll) ` remplace le programme en cours par un autre. Si execlp réussit, les lignes suivantes ne sont jamais exécutées. Les paramètres sont : l'indication de l'exécutable à lancer, les parametres à transmettre au main() de l'exécutable, le pointeur NULL pour marquer la fin. 
s. 

# Affichage de bienvenue

On se contente dans un premier temps d'afficher les messages de bienvenue parcequ'on est poli dans notre shell : 
```c
static void display_welcome(void) {
    size_t len = strnlen(WELCOME_MSG, sizeof(WELCOME_MSG));
    (void)write(STDOUT_FILENO, WELCOME_MSG, len);
}
```
Extrait du code1 ( TP1/src/ code1.c )

Les affichages sont réalisés avec l'appel système write, qui écrit directement à l'écran.
La saisie est lue avec l'appel système read dans la fonction display_prompt() . 


# Gestion d'une commande de l'utilisateur 
On souhaite ensuite que le shell soit capable de lire une commande de l'utilisateur,  l'executer  et attendre une eventuelle autre commande. Soucis : on ne peut pas se contenter de l'utilisation d'un simple read() car la touche Entrée ajoute un retour à la ligne à la fin du texte. Solution : on réalise la fonction read_command() code2 ( TP1/src/code2.c). Le programme supprime le retour à la ligne et termine la chaîne par le caractère \0. Sans cette étape, le nom de la commande serait incorrect.


On crée ensuite un processus enfant à l'aide de fork() dans le main qui éxecute la commande de l'utilisateur va execlp qui remplace le processus parent par l'enfant, le parent ( shell) est mis en attente : 

```c
  pid_t pid = fork();

    /* error process , the fork didnt worked */
    if (pid < 0) {
        perror("fork");
        return;
    }
    /* cas du controle D */
    if (pid == 0) {

        /* Child process: replace with the requested command */
        execlp(cmd, cmd, NULL);
        perror("exec");
        _exit(EXIT_FAILURE);
    }
```
Extrait de ( TP1/src/code2.c fonction execute_simple_command )


On souhaite afficher ( par exemple) la date , cela se fait via l'utilisation du fils qui possède déjà la commande date lorsqu'on appelle le fils ( cf code ci-dessus) . 

# Exit 
On souhaite ensuite pouvoir quitter le shell avec un ctrl^D  et afficher un petit message (car on est poli)  :

```c
if (bytes_read == 0) {
            write(STDOUT_FILENO, BYE_MSG, strnlen(BYE_MSG, sizeof (BYE_MSG)));
            break;
        }

        if (strnlen(cmd, sizeof(cmd)) > 0) {
            if (strncmp(cmd, EXIT_MSG, sizeof(cmd)) == 0){
            write(STDOUT_FILENO, BYE_MSG, strnlen(BYE_MSG, sizeof (BYE_MSG)));
            break;
        }
            execute_simple_command(cmd);
        }
```
Extrait du code3.c (tp1/src/code3.c)
Lorsqu'on fait ctrlD , le buffer est vide. Dans ce cas là, si le buffer est nul,  on affiche BYE_MSG sur la console puis on quitte le shell. 

## Conclusion 
- Nous avons réalisé la première partie du shell : affichage de message de bienvenue,  capable de lire et executer la commande d'un utilistaeur via l'utilisation d'un proecss fils.
- Gestion du exit via ctrl D et affichage d'un message
- Les commandes valides sont : ls , date, exit

Point d'amélioration : permettre l'affichage de fortune ( utilisation d'une autre librairie) 



## TP2 - Shell la suite 


### Objectifs 

- Réaliser un micro shell enseah, affichant les codes de sortie et les temps d’exécution
des programmes lancés. 
- On doit pouvoir afficher : l'état du programme , si il s'est bien terminé , ainsi que les temps d'éxecutions 
- Passer en entrée  PLUSIEURS arguments 

Nouvelles fonctions utilisées (issues des libraries) : 

- `int snprintf( char * restrict buffer, size_t bufferSize, const char * restrict format, ... )`  permet de produire une chaîne de caractères formatée dans un buffer  pré-alloué. La fonction retourne le nombre de caractères qui auraient été produits si le buffer avait été suffisamment grand
- `write (int fd , void * buf , size_t count)` écrit jusqu'à count octets dans le fichier associé au descripteur fd depuis le tampon pointé par buf.
- `read (int fd , void * buf , size_t count)` lit jusqu'à count octets depuis le descripteur de fichier fd dans le tampon pointé par buf 
- `fork()` crée une copie du processus parent 
- `clock_gttime()`  récupère l'heure courante d'une horloge donnée avec une précision à la nanoseconde
- `char * strtok( char * string, const char * delimiters )` permet d'extraire, un à un, tous les éléments syntaxiques (les tokens) d'une chaîne de caractère


# Affichage du code de retour (ou du signal) de la commande précédente dans le prompt 
Jusqu'à présent, affichait des choses simples comme bye bye , l'heure ou encore la fortune grace aux commandes tappées par l'utilisateur. On souhaite maintenant préciser le type de sortie : si il s'agit d'un process qui s'est mal terminé ( ou bien terminé) , si il s'agit d'un signal qui a été kill etc etc. On rappelle que les différents types de signaux sont résumés comme ci-dessous : 

| N° | Nom | Description |
| :--- | :--- | :--- |
| 1 | SIGHUP | Fin de session (HANG UP) |
| 2 | SIGINT | Interruption clavier (ctrl-C) |
| 4 | SIGILL | Instruction illégale |
| 8 | SIGFPE | Floating-point exception |
| 9 | SIGKILL | Termine le processus immédiatement (KILL) |
| 10 | SIGUSR1 | Signal utilisateur 1 |
| 11 | SIGSEGV | Violation de mémoire (SEGFAULT) |
| 12 | SIGUSR2 | Signal utilisateur 2 |
| 13 | SIGPIPE | Broken PIPE - Erreur PIPE sans lecteur |
| 14 | SIGALRM | Temporisation écoulée (`alarm`) |
| 15 | SIGTERM | Signal de terminaison |
| 17 | SIGCHLD | Modification du statut d’un processus fils |
| 31 | SIGSYS | Erreur d'appel système ... |

(cf poly de cours) 
On modifie pour cela display  prompt en ajoutant ces lignes 

```c
  // If the latest status was 0 ( nothing )=> end 
    if (last_status.has_status==0) {
        written = snprintf(prompt, sizeof(prompt), "%s%s", PROMPT_BASE, PROMPT_END);

    // if the latest status is a signal , print its value and end 
    } else if (last_status.is_signal) {
        written = snprintf(prompt, sizeof(prompt), "%s [sign:%d]%s",
                           PROMPT_BASE, last_status.value, PROMPT_END);

    // if the programm ended well ( no interruptions or kill or stuff ... )
    } else {
        written = snprintf(prompt, sizeof(prompt), "%s [exit:%d]%s",
                           PROMPT_BASE, last_status.value, PROMPT_END);
    }
```
On s'intéresse pour cela au statut du process précédent à l'aide d'une structure qui possède 3 caractéristiques :has_status; is_signal; int value;. 
On distingue 3 cas : 
- Premier cas : le statut précédent était nul : dans ce cas là le processus a été achevé. Le process actuel doit etre en attente d'un nouveau prompt de l'utilisateur 
- Deuxième cas : le statut est un signal. Dans ce cas là on affiche le type de signal ( conformémentau tableau ci-dessus) puis le prompt de fin 
- Troisième cas : le programme s'est terminé ( cela peut etre d'un kill ou autre). Quoiqu'il arrive, on affiche le type de sortie ( si il a té kill ou interrompu etc ) ainsi que le prompt de fin. 

Pour améliorer ce code, on rajoute dans la strcuture un argument elapsed_ms qui contient le temps d'éxecution du process. On crée une fonction elapsed_ms_between() ( pas très intéressant c'est juste une différence entre le début et la fin  grace à l'appel a la fonction clock_gettime()) qu'on appelle dans le main.

```c
res.elapsed_ms = elapsed_ms_between(start, end);
```

# Exécution d’une commande complexe (avec arguments)
Nouveau point d'amélioration : pouvoir etre capable de passer plusieurs arguments ! 
L'obkectif est ici de pouvoir lire plusieurs arguments.On modifie donc la fonction execute_command() :


```c
char cmd_copy[CMD_BUF_SIZE];
    char*  argv[MAX_ARGS];  // (argument vector)  List of arguments  
    int argc = 0;          // Number of arguments 

    // Copy cmd in a buffer cmd_copy because strtok modifies the string in place 
    snprintf(cmd_copy, sizeof(cmd_copy), "%s", cmd);

    // strtok : Slices cmd_copy each time there is a \t * 
    char* token = strtok(cmd_copy, " \t");


    // loop : at the end of this loop, argv contains the tokens (different slices of the cmd )
    while (token != NULL && argc < MAX_ARGS - 1) {
        argv[argc] = token;
        argc=argc+1;

        token = strtok(NULL, " \t");
    }
```
Extrait de execute_complexe_command() code4.c
On récupère les argc arguments de argv ( argument vector) qui contient l'ensemble des arguments écrits par l'utilisateur. On crée une copie  cmd_copy dans une autre liste. On découpe ensuite cette chaine grace à strtok() (dans la boucle while) pour récuperer chacune des commandes tappées par l'utilisateur que seront executés une à une. 



## Conclusion 
- Temps d'affichage des processus et resultats des commandes valides 
- Possibilité de gérer plusieurs arguments donnés par l'utilisateur 










