#include<stdio.h>
#include<hunspell/hunspell.h>
#include<string.h>

int main(void)
{

        //1. Declare a Hunhandle pointer named english and spanish
        Hunhandle * spanish;
        Hunhandle * english;
    
        //2. Initialize english and spanishusing Hunspell_create()
        //   Pass the English .aff and .dic file paths
        english = Hunspell_create("/usr/share/hunspell/en_US.aff", "/usr/share/hunspell/en_US.dic");
        //2.A Check whether the pointer is NULL for englis if so, pass ERROR and return -1
        if(english == NULL)
        {
            fprintf(stderr, "Could not load the English Hunspell dictionary\n");
            return -1;
        }
        //2. Pass the Spanish .aff and .dic file paths
        spanish = Hunspell_create("/usr/share/hunspell/es_ES.aff", "/usr/share/hunspell/es_ES.dic");
        //2.B Check is Spanish is NULL, if so pass ERROR and return -1
        if(spanish == NULL)
        {
            fprintf(stderr, "Could not load the Spanish Hunspell dictionary\n");
            Hunspell_destroy(english);
            return -1;
        }

        //3. Declare a character array named word with a size of 256, user input
        printf("Enter a word to check: \n");
        char word[256];
        char *verifyWord = fgets(word, sizeof(word), stdin);
        //3.A Check if the input is NULL, if so pass ERROR and return -1
        if(verifyWord == NULL)
        {
            fprintf(stderr, "Could not read the input word\n");
            Hunspell_destroy(english);
            Hunspell_destroy(spanish);
            return -1;
        }
        //   Remove the newline character from the input
        word[strcspn(word, "\n")] = '\0';
        //4. Pass the dictionary pointer and word
        //   to Hunspell_spell().
        //   Store the returned interger
        int returnedEnglish = Hunspell_spell(english, word);
        int returnedSpanish = Hunspell_spell(spanish, word);
        //5. If the return is nonzero, print "Correct".
        //   Otherwise, print "Incorrect".
        if(returnedEnglish || returnedSpanish)
        {
            puts("Correct");
        }
        else
        {
            puts("Incorrect");
        }


        //6. Destroy the Hunspell instance
        Hunspell_destroy(english);
        Hunspell_destroy(spanish);
        return 0;
}
