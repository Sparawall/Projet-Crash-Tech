


#définition des dossier cibles
BUILD_DIR = systeme/build
INCLUDES_DIR = systeme/code/headers
SCRIPTS_DIR = systeme/code/scripts
#définition des nom de fichier
EXEC_NAME = crashTech


#commande en fonction du systeme
ifeq ($(OS),Windows_NT)
    RM = del /Q
    EXE = $(EXEC_NAME).exe
	MAKE_BUILD_DIR = if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	REMOVE_BUILD_DIR = if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"
else
    RM = rm -f
    EXE = $(EXEC_NAME)
	MAKE_BUILD_DIR = mkdir -p $(BUILD_DIR)
	REMOVE_BUILD_DIR = rm -rf $(BUILD_DIR)
endif

#définition des parametres de commande, d'indication de WARNING lors de compilation des fichiers ecrit en C
CFLAGS = -Wall -Wextra -I$(INCLUDES_DIR)
LDFLAGS = -L$(SDL_DIR)/lib



#définition de la liste nommé SRC des .c 
SRC = $(wildcard $(SCRIPTS_DIR)/*.c)
#définition de la liste OBJ de .o basé sur les noms des fichier de SRC
OBJ = $(SRC:$(SCRIPTS_DIR)/%.c=$(BUILD_DIR)/%.o)




#commande d'origine effectuer par défaut par l'appelle du fichier make
all: cleanALL $(BUILD_DIR) exec



#crée un dossier build si il n'existe pas
$(BUILD_DIR):
	$(MAKE_BUILD_DIR)

#crée les fichier .o dans le dossier build
$(BUILD_DIR)/%.o : $(SCRIPTS_DIR)/%.c
	gcc $(CFLAGS) -c $< -o $@

#crée l'executable
exec : $(OBJ)
	gcc $^ -o $(EXEC_NAME) $(LDFLAGS)




#supprime le dossier build et tout les .o qu'il possède
cleanO :
	$(REMOVE_BUILD_DIR)

#supprime l'executable
cleanEXE :
	$(RM) $(EXE)

#suprime tout
cleanALL : cleanEXE cleanO

#supprime tout pour recompiler l'intégralité
re : cleanALL exec
