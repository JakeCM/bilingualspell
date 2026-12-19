#include<stdio.h>
#include<hunspell/hunspell.h>
#include<string.h>
// Define a structure to hold dictionary information
typedef struct
{
    const char *language;
    const char *affPath;
    const char *dicPath;
    Hunhandle *handle;

} Dictionary;


int main(void)
{
        //1. Declare two Dictionary structures, one for English and one for Spanish
        Dictionary englishDict = {
            .language = "English",
            .affPath = "/usr/share/hunspell/en_US.aff",
            .dicPath = "/usr/share/hunspell/en_US.dic",
            .handle = NULL
        };
        Dictionary spanishDict = {
            .language = "Spanish",
            .affPath = "/usr/share/hunspell/es_ES.aff",
            .dicPath = "/usr/share/hunspell/es_ES.dic",
            .handle = NULL
        };
        //2. Hunhandle_create for englishDict.handle -> Dictionary class
        englishDict.handle = Hunspell_create(
            englishDict.affPath,
            englishDict.dicPath
        );
        // 2.A Check whether the pointer is NULL for english if so, pass ERROR and return -1
        if(englishDict.handle == NULL)
        {
            fprintf(stderr, "Could not load the %s Hunspell dictionary\n", englishDict.language);
            return -1;
        }
        //2. Hunhandle_create for spanishDict.handle -> Dictionary class 
        spanishDict.handle = Hunspell_create(
            spanishDict.affPath,
            spanishDict.dicPath
        );
        //2.B Check is Spanish is NULL, if so pass ERROR and return -1.
        if(spanishDict.handle == NULL)
        {
            fprintf(stderr, "Could not load the %s Hunspell dictionary\n", spanishDict.language);
            Hunspell_destroy(englishDict.handle);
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
            Hunspell_destroy(englishDict.handle);
            Hunspell_destroy(spanishDict.handle);
            return -1;
        }
        //   Remove the newline character from the input
        word[strcspn(word, "\n")] = '\0';
        //4. Pass the dictionary pointer and word
        //   to Hunspell_spell().
        //   Store the returned interger
        int returnedEnglish = Hunspell_spell(englishDict.handle, word);
        int returnedSpanish = Hunspell_spell(spanishDict.handle, word);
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
        Hunspell_destroy(englishDict.handle);
        Hunspell_destroy(spanishDict.handle);
        return 0;
}
