# define _CRT_SECURE_NO_WARNINGS
# define CLEAR system("cls")
# define PAUSE system("pause")
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <windows.h>
# include <time.h>
//=================================================================================================================================
// acomodar stats
typedef struct {
	char name[30];
	int hp;
	int maxHp;
	int def;
	int atck_1;
	int atck_2;
	int atck_3;
	float crt_prob;
	float crt_dmg;
	int doge;
	int heal;
	int exp;
	int maxExp;
	int expBonus;
	int lvl;
	int strenght;
	int intelligence;
	int dexterity;
	int expMultiplayer;
	int expHolder;
} CHARACTER;
//========================================================================================================================
CHARACTER create_characther(CHARACTER class1, CHARACTER class2);
CHARACTER leveling(CHARACTER *classSelected);
int playerAction(CHARACTER player, CHARACTER enemie);
int enemieAction(CHARACTER enemie);
int applyAction(CHARACTER *player, CHARACTER *enemie, int choise);
void endBattle(CHARACTER *player, CHARACTER *enemie);
void heal(CHARACTER *player);
void skillsUpdate(CHARACTER *player);
int yesNoCritic(CHARACTER *player);
void criticDamage(CHARACTER* player,CHARACTER *enemie, int *choise);
int yesNoDogde(CHARACTER *player);
void noCriticDamage(CHARACTER *player);
//========================================================================================================================
void main() {
	int playerChoise = 0;
	int enemieChoise = 0;
	CHARACTER barbarian = {
	 "Barbarian",
	 0,// hp
	 0,// max hp
	 2,// def
	 10,// atck 1
	 15,// atck 2
	 20,// atck 3
	 20.0,// crt porb
	 0.0,// crt damage
	 80.0,// dodge decidir 
	 20,// heal
	 100,  // exp
	 100,// max exp
	 0,// bonus exp
	 0,// level
	 15,// strength 
	 5,// intelligence
	 5,// dexterity
	 2,// exp kultiplayer
	 5,// exp holder
	 
	};


	CHARACTER mage = {
		"Mage",
		0,
		0,
		5,
		15,
		35,
		25,
		0.0,
		0.0,
		0.0,
		20,
		100,
		100,
		0,
		0,
		6,
		15,
		4,


	};
	CHARACTER enemie1 = {
		"Troll",// name
		100,// hp
		30,// max hp
		10,// def
		5,// atck 1
		10,// ack 2
		45,// atck 3
	    80,// crt prob
		80.0,// crt damage
		80.0,// dodge
		0,// heal 
		0,// exp
		0,// max exp
		0,// bonus exp
		0,// level
		0,// strength 
		0,// inteligence
		0, // dexteirty
		0,// exp multiplayer
		0,// exp jholder
	};

	
	
	CHARACTER player = create_characther(barbarian, mage);
	
	leveling(&player);

	printf("Fight againts troll!!!!\n"); PAUSE; CLEAR;

	while (enemie1.hp > 0 && player.hp > 0) {
		playerChoise = playerAction(player, enemie1);
		applyAction(&player, &enemie1, playerChoise);
		
		PAUSE;
		if (enemie1.hp > 0) {
			enemieChoise = enemieAction(enemie1);
			applyAction(&enemie1, &player, enemieChoise);
			PAUSE;
		}

		else  {
			CLEAR;
			printf("\nYou have defeated the troll\n");

		}
		PAUSE;
		CLEAR;

	}
}
//==========================================================================================================================
// create classes 2 of them: Barbaro, Mago
CHARACTER create_characther(CHARACTER class1, CHARACTER class2) {
	int option = 0;
	printf("|===============|\n");
	printf("|CLASS SELECTION|\n");
	printf("|===============|\n");

	printf("\nPlease select a class:\n "); 
	;
	printf("\n\tEtner 1 For Barbarian.\n");
	// stats del barabro
	printf("\n\tEnter 2 For Mage.\n");
	// stats del Mage 
	scanf("%d", &option); PAUSE; CLEAR;
	

	if (option == 1) {
		printf("|===============|\n");
		printf("|CLASS SELECTION|\n");
		printf("|===============|\n");
		
		printf("You have selected : %s\n", class1.name); PAUSE; CLEAR;
		return class1;

	}// end of if 1
	else if (option == 2) {
		printf("|===============|\n");
		printf("|CLASS SELECTION|\n");
		printf("|===============|\n");

		printf("You have selected: %s\n", class2.name); PAUSE; CLEAR;
		return class2;

	}// end of if 2 
}// end of select class
//===========================================================================================================================
CHARACTER leveling(CHARACTER *classSelected) {
int countExpUsed = 5;
int expToUse = 0;
int cond = 0;
int multiplayer = 2;

skillsUpdate(classSelected);

	if (classSelected->exp == classSelected->maxExp) {
		printf("|===============|\n");
		printf("|   STAT TREE   |\n");
		printf("|===============|\n");
		printf("\nYou have 5 points to distribute in your stats.\n"); PAUSE; CLEAR;
		
		while (cond != 1) {
			printf("|===============|\n");
			printf("|   STAT TREE   |\n");
			printf("|===============|\n");
			printf("\nRamining points: %d\n", countExpUsed);
		
			if (countExpUsed != 0 && countExpUsed > 0) {
				printf("\n\tHow many points you want to use in strength:\n");
				scanf("%d", &expToUse);

				if (expToUse <= 5 && classSelected->strenght < 25) {
					classSelected->strenght += expToUse;
					countExpUsed -= expToUse;
					cond = 1;
					continue;
				}
				else if (expToUse > 5 && classSelected->strenght < 25) {
					printf("\nYou cant enter more than %d points to a skill\n", countExpUsed); PAUSE; CLEAR;
					continue;
				}// end of else
				else if (classSelected->strenght == 25) {
					printf("You cant enter more than 25 points to each skill");
					cond = 1;
					continue;
				}
			}
			cond = 1;

		}// enf of if 
		cond = 0;
		CLEAR;

		while (cond != 1) {
			printf("|===============|\n");
			printf("|   STAT TREE   |\n");
			printf("|===============|\n");
			printf("\nRamining points: %d\n", countExpUsed);

			if (countExpUsed != 0 && countExpUsed > 0) {
				printf("\n\tHow many points you want to use in Intelligence:\n");
				scanf("%d", &expToUse);

				if (expToUse <= countExpUsed && classSelected->intelligence < 25) {
					classSelected->intelligence += expToUse;
					countExpUsed -= expToUse;
					cond = 1;
					continue;
				}
				else if (expToUse > countExpUsed && classSelected->intelligence < 25) {
					printf("\nYou cant enter more than %d points to a skill\n", countExpUsed); PAUSE; CLEAR;
					continue;
				}// end of else
				else if (classSelected->intelligence == 25) {
					printf("You cant enter more than 25 points to each skill");
					cond = 1;
					continue;
				}
			}
		    cond = 1;
		

		}// enf of if 
		cond = 0;
		CLEAR;
		
		while (cond != 1) {
			printf("|===============|\n");
			printf("|   STAT TREE   |\n");
			printf("|===============|\n");

			printf("\nRamining points: %d\n", countExpUsed);
			if (countExpUsed != 0 && countExpUsed > 0) {
				printf("\n\tHow many points you want to use in Dexterity:\n");
				scanf("%d", &expToUse);

				if (expToUse <= countExpUsed && classSelected->dexterity < 25 ) {
					classSelected->atck_1 += expToUse;
					countExpUsed -= expToUse;
					cond = 1;
					continue;
				}
				else if (expToUse > countExpUsed && classSelected->dexterity < 25) {
					printf("\nYou cant enter more than %d points to a skill\n", countExpUsed); PAUSE; CLEAR;
					continue;
				}// end of else
				else if (classSelected->dexterity == 25) {
					printf("You cant enter more than 25 points to each skill");
				}
			}
			cond = 1;

		}// enf of if 
		cond = 0;
		CLEAR;
		
	}// end of outer if 
	// display all stats 
	if (countExpUsed == 0) {
		printf("You have set all your skill points!\n"); PAUSE;
	}
	else {
		return;
	}
	
	classSelected->lvl += 1;

	if (classSelected->lvl % 5 == 0) {
		classSelected->maxExp += classSelected->expHolder * classSelected->expMultiplayer;
	}

	printf("Health: %d\n", classSelected->hp);
	printf("Soft Attack: %d\n", classSelected->atck_1);
	printf("Strong Attack: %d\n", classSelected->atck_2);
	printf("Healing: %d\n", classSelected->heal);

	// añadir la suma de la experiencia maxima. Cada vez cuesta mas subir de nivel (bucle: por cada nivel sube tanto , si el nivel )
	// (se divide entre 5 añadir +1 a multiplicador para que cueste mas)

}// end of leveling
//=============================================================================================================================
int playerAction(CHARACTER player, CHARACTER enemie) {
	int action = 0;
	int cond = 0;
	

	while (cond == 0) {
		printf("|=================================|\n");
		printf("|What skill do you want to use:   |\n");
		printf("|=================================|\n");
		printf("|1. Soft Attack   2. Strong Attack|\n");
		printf("|3. Atack 3       4. Heal         |\n");
		printf("|=================================|\n");

		printf("|Your HP: %d  |", player.hp);
		printf("|Troll HP: %d    |\n", enemie.hp);
		printf("===================================\n");
		

		scanf("%d", &action);

		if (action == 1) {
			return 1;
		}
		else if (action == 2) {
			return 2;
		}
		else if (action == 3) {
			return 3;
		}
		else if (action == 4) {
			return 4;
		}
		else {
			printf("Please select one of the options\n");
			PAUSE;
			CLEAR;
			continue;
		}
	}


}// end of player action
//=========================================================================================================================
int enemieAction(CHARACTER enemie) {
	// para dificultad tendra un parametro extra que sera el return value de dificulty. eso camnbiara los numeros 
	srand(time(NULL));
	int probability = rand() % 101;

	if (probability < 70) {
		return 1;
	}// end of if 

	if (probability > 70) {
		return 2;
	}
	

}// end of enemie Action
//==============================================================================================================
int applyAction(CHARACTER *player, CHARACTER *enemie, int choise) {
	// aplicar doge y ciritco aqui 
	// calc ctr prob
	// calc doge 
	// condiciones 

	if (yesNoCritic(player) == 0 && yesNoDogde(enemie) == 0) {
		if (choise == 1) {
			enemie->hp -= player->atck_1;
			printf("%s has done %d Damage to %s\n", player->name, player->atck_1, enemie->name);
		}
		else if (choise == 2) {
			enemie->hp -= player->atck_2;
			printf("%s has done %d Damage to %s\n", player->name, player->atck_2, enemie->name);
		}

		else if (choise == 3) {
			enemie->hp -= player->atck_3;
			printf("%s has done %d Damage to %s\n", player->name, player->atck_2, enemie->name);
		}
	}// no critic and no dogde

	if (yesNoCritic(player) == 1 && yesNoDogde(enemie) == 0) {
		criticDamage(player, enemie, choise);
		printf("end battle Critic"); PAUSE;
	}

	if (yesNoCritic(player) == 1 && yesNoDogde(enemie) == 1) {
		printf("%s has dodge the attack", enemie->name);
		printf("DOGDE"); PAUSE;

	}

	if (yesNoCritic(player) == 0 && yesNoDogde(enemie) == 1) {
		printf("%s has dodge the attack", enemie->name);
		printf("DOGDE"); PAUSE;
	}

	
	if (choise == 4) {
		player->hp += player->heal;
		heal(player);
	
		// aplicar damage reduction segun DEF
	}

}// end of apply action
//==============================================================================================================
void endBattle(CHARACTER *player, CHARACTER *enemie) {
	if (player->name == "Barbarian") {
		player->hp = 150;
	}// end of if 

	if (player->name == "Mage") {
		player->hp = 120;
	}// end of if 

	player->exp = enemie->exp;

	printf("You have won %d exp points!", enemie->exp);
	// dependiendo de la cantidad de exp bonus mas puntos de xp 
	// añadir heal(revisar primero). Al finalizar battalla siempre se recupera lo que haya en heal de vida
	
}
//==================================================================================================================
void heal(CHARACTER* player) {

	int overHp = player->hp;
	if (player->hp > player->maxHp) {
		 player->hp = player->maxHp;
		 overHp -= player->maxHp;
		 printf("%s has healed %d points", player->name, overHp);
		 
	}
	else {
		player->hp += player->heal;
		printf("%s has healed %d points", player->name, player->heal);
	}
}// end of heal
//==========================================================================================================================
void skillsUpdate(CHARACTER* player) {
	// revisar esto 
	int i = 0;
	for (i = 0; i < player->strenght; i++) {
		player->maxHp += 10;
		player->hp = player->maxHp;
		player->def += 4;
		// hp debe ponerse en su lugar 
		if(player->name == "Barbarian") {
			player->atck_1 += 5;
			player->atck_2 += 5;
			player->atck_3 += 5;
			player->crt_dmg += 2;
		
		}// end of if 

	}

	for (i = 0; i < player->intelligence; i++) {
		player->expBonus += 2;
		player->heal += 3;

		if (player->name == "Mage") {
			player->atck_1 += 5;
			player->atck_2 += 5;
			player->atck_3 += 5;
			player->crt_dmg += 2;

		}// end of if 
	}

	for (i = 0; i < player->dexterity; i++) {
		if (player->name != "Picaro") {
			player->crt_prob += 3;
			player->crt_dmg += 10;
			player->doge += 3;
		}
		if (player->name == "Picaro") {
			player->atck_1 += 5;
			player->atck_2 += 5;
			player->atck_3 += 5;
			player->crt_dmg += 4;
			player->crt_prob += 3;
			player->doge += 3;

		}// end of if 

	}
}// end of skills Update 
//===========================================================================================================================
int yesNoCritic(CHARACTER* player) {
	srand(time(NULL));

	int comfirmCritic = rand() % 101;

	if (comfirmCritic > player->crt_prob) {
		return 1;
	}// end of if
	else if (comfirmCritic < player->crt_prob) {
		return 0;
	}// end of else if 
	
	
}// end of yesNoCritic
//============================================================================================================================
void criticDamage(CHARACTER* player,CHARACTER *enemie, int *choise) {
	int damage = 0;
	float damageCritic = 0;
	
		if (choise == 1) {
			damageCritic = player->atck_1 * (100 / player->crt_dmg);
			damage = player->atck_1 + (int)damageCritic;
			enemie->hp -= damage;
			printf("%s has done %d critical strike to %s\n", player->name, damage, enemie->name);
		}
		else if (choise == 2) {
			damageCritic = player->atck_2 * (100 / player->crt_dmg);
			damage = player->atck_2 + (int)damageCritic;
			enemie->hp -= damage;
			printf("%s has done %d critical strike to %s\n", player->name, damage, enemie->name);
		}
		else if (choise == 3) {
			damageCritic = player->atck_3 * (100 / player->crt_dmg);
			damage = player->atck_3 + (int)damageCritic;
			enemie->hp -= damage;
			printf("%s has done %d critical strike to %s\n", player->name, damage, enemie->name);
		}

}// end of critic damage
//==========================================================================================================================
int yesNoDogde(CHARACTER* player) {
	srand(time(NULL));
	int comfirmDogde = rand() % 101;

	if (comfirmDogde > player->doge) {
		return 1;
	}// end of if 

	else if (comfirmDogde < player->doge) {
		return 0;
	}// end of else if

}// end of yesNO dogde
//=======================================================================================================================
// int applyAttack(CHARACTER player, CHARACTER player2, int action);   How should be apply attack
// if (action == 1) then player.(the number that is according to the action) = whatever
// struct por referencia 