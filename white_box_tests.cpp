//======= Copyright (c) 2025, FIT VUT Brno, All rights reserved. ============//
//
// Purpose:     White Box - test suite
//
// $NoKeywords: $ivs_project_1 $white_box_tests.cpp
// $Author:     Andrej Bliznak <xblizna00@stud.fit.vutbr.cz>
// $Date:       $2025-02-19
//============================================================================//
/**
 * @file white_box_tests.cpp
 * @author Andrej Bliznak
 *
 * @brief Implementace testu hasovaci tabulky.
 */

#include <vector>

#include "gtest/gtest.h"
#include "white_box_code.h"

//============================================================================//
// ** ZDE DOPLNTE TESTY **
//
// Zde doplnte testy hasovaci tabulky, testujte nasledujici:
// 1. Verejne rozhrani hasovaci tabulky
//     - Vsechny funkce z white_box_code.h
//     - Chovani techto metod testuje pro prazdnou i neprazdnou tabulku.
// 2. Chovani tabulky v hranicnich pripadech
//     - Otestujte chovani pri kolizich ruznych klicu se stejnym hashem
//     - Otestujte chovani pri kolizich hashu namapovane na stejne misto v
//       indexu
//============================================================================//

class EmptyMap : public ::testing::Test {
   protected:
    hash_map* map;

    virtual void SetUp() {
        map = hash_map_ctor();
    }
    virtual void TearDown() {
        hash_map_dtor(map);
    }
};

class NonEmptyMap : public ::testing::Test {
   protected:
    hash_map* map;

    virtual void SetUp() {
        map = hash_map_ctor();
    }
    virtual void TearDown() {
        hash_map_dtor(map);
    }
};
/**************************EMPTY MAP************************************************/
TEST_F(EmptyMap, Ctor) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne

    ASSERT_EQ(hash_map_size(map), 0);  // overenie ze mapa je prazdna teda nema rozmer 8kk
}

TEST_F(EmptyMap, Dtor) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne
    ASSERT_EQ(hash_map_size(map), 0);
}

TEST_F(EmptyMap, Clear) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne
    ASSERT_EQ(hash_map_size(map), 0);

    hash_map_clear(map);
    EXPECT_EQ(hash_map_size(map), 0);
    EXPECT_TRUE(map->first == NULL);  // podla definicie by clear mal nastavit prvy
    EXPECT_TRUE(map->last == NULL);   // a posledny prvok na NULL
}

TEST_F(EmptyMap, Size) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne
    ASSERT_EQ(hash_map_size(map), 0);

    ASSERT_TRUE(hash_map_size(map) == 0);  // prazdna mapa musi byt size = 0
}

TEST_F(EmptyMap, Reserve) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne
    ASSERT_EQ(hash_map_size(map), 0);

    EXPECT_EQ(hash_map_capacity(map), 8);
    EXPECT_EQ(hash_map_reserve(map, 16), OK);
    ASSERT_EQ(hash_map_capacity(map), 16);
    EXPECT_EQ(hash_map_reserve(map, 16), OK);
}

TEST_F(EmptyMap, Capacity) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne
    ASSERT_EQ(hash_map_size(map), 0);

    EXPECT_EQ(hash_map_capacity(map), 8);

    hash_map_reserve(map, 16);
    EXPECT_EQ(hash_map_capacity(map), 16);
}

TEST_F(EmptyMap, Contains) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne
    ASSERT_EQ(hash_map_size(map), 0);

    EXPECT_FALSE(hash_map_contains(map, "aloha"));  // ted prazdna mapa by nemala obsahovat ziaden kluc
}

TEST_F(EmptyMap, Put) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne
    ASSERT_EQ(hash_map_size(map), 0);
    size_t starting_capacity = hash_map_capacity(map);
    EXPECT_EQ(starting_capacity, 8);

    EXPECT_EQ(hash_map_put(map, "hola", 6), OK);  // true mapa je prazdna vkladame platny kluc s value
    EXPECT_EQ(hash_map_size(map), 1);             // kontrola size po vlozeni

    hash_map_clear(map);
    ASSERT_EQ(hash_map_size(map), 0);

    EXPECT_EQ(hash_map_put(map, "hola", 6), OK);
    EXPECT_EQ(hash_map_put(map, "lala", 7), OK);
    EXPECT_EQ(hash_map_put(map, "hola", 44), KEY_ALREADY_EXISTS);
    EXPECT_EQ(hash_map_put(map, "jjks", 32), OK);
    EXPECT_EQ(hash_map_put(map, "jojo", 22), OK);
    EXPECT_EQ(hash_map_put(map, "haha", 34), OK);
    EXPECT_EQ(hash_map_put(map, "kila", 2), OK);
    ASSERT_EQ(hash_map_size(map), 6);

    // malo by nastat pri 6 prvkoch
    // (2/3)*8 ~ 5.3
    // overime reallokaciu
    EXPECT_GT(hash_map_capacity(map), starting_capacity);  // kontrola ci sa kapaicta naozaj zvacsila orpoti povodnej
}

TEST_F(EmptyMap, Pop) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne
    ASSERT_EQ(hash_map_size(map), 0);

    int value;
    EXPECT_EQ(hash_map_pop(map, "glass", &value), KEY_ERROR);
    ASSERT_EQ(hash_map_size(map), 0);
    ASSERT_FALSE(hash_map_contains(map, "glass"));
}

TEST_F(EmptyMap, Get) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne
    EXPECT_EQ(hash_map_size(map), 0);

    int value;
    EXPECT_EQ(hash_map_get(map, "ahaha", &value), KEY_ERROR);
    ASSERT_EQ(hash_map_size(map), 0);
}

TEST_F(EmptyMap, Remove) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne
    ASSERT_EQ(hash_map_size(map), 0);

    EXPECT_EQ(hash_map_remove(map, "sound"), KEY_ERROR);
}
//////////////////////////////////**********************/////////////////////////////
TEST_F(NonEmptyMap, Ctor) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne

    hash_map_put(map, "aloha", 5);
    hash_map_put(map, "joman", 2);
    hash_map_put(map, "aloha", 3);
    ASSERT_EQ(hash_map_size(map), 2);  // overenie poctu prvkov v mape (ocakavame size=2 kedze "aloha" je duplikovana)

    hash_map_put(map, "bark", 5);
    hash_map_put(map, "jona", 3);
    ASSERT_EQ(hash_map_size(map), 4);  // rovnaka hodnota nie je problematicka
}

TEST_F(NonEmptyMap, Dtor) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne

    hash_map_put(map, "aloha", 5);     // pridavame prvok
    hash_map_put(map, "test", 12);     // pridavame prvok
    ASSERT_EQ(hash_map_size(map), 2);  // ocakavame size=1 kedze sme pridali prvok

    // nasledne volame destructor po ktorom ocakavame prazdnu hashmapu
}

TEST_F(NonEmptyMap, Clear) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne

    hash_map_put(map, "aloha", 5);     // pridavame prvok
    hash_map_put(map, "test", 12);     // pridavame prvok
    ASSERT_EQ(hash_map_size(map), 2);  // ocakavame size=1 kedze sme pridali prvok

    hash_map_clear(map);
    EXPECT_EQ(hash_map_size(map), 0);
    EXPECT_TRUE(map->first == NULL);  // podla definicie by clear mal nastavit prvy
    EXPECT_TRUE(map->last == NULL);   // a posledny prvok na NULL

    for (unsigned i = 0; i < map->allocated; i++) {
        EXPECT_TRUE(map->index[i] == NULL);
    }
}

TEST_F(NonEmptyMap, Size) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne

    ASSERT_TRUE(hash_map_size(map) == 0);  // prazdna mapa musi byt size = 0
    hash_map_put(map, "aloha", 5);         // pridavame prvok
    hash_map_put(map, "test", 12);         // pridavame prvok
    ASSERT_TRUE(hash_map_size(map) == 2);  // po pridani 2 prvkov musi mat size = 2

    int value;
    hash_map_pop(map, "aloha", &value);
    ASSERT_TRUE(hash_map_size(map) == 2);  // po odobrati sa size nemeni, ukazuje pocet
                                           // pridanych prvkov
}

TEST_F(NonEmptyMap, Reserve) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne

    EXPECT_EQ(hash_map_capacity(map), 8);

    hash_map_put(map, "aloha", 5);   // pridavame prvok
    hash_map_put(map, "test", 12);   // pridavame prvok
    hash_map_put(map, "hindi", 12);  // pridavame prvok

    EXPECT_EQ(hash_map_reserve(map, 16), OK);        // chyba pri implementacii kodu, prvky
    EXPECT_EQ(hash_map_contains(map, "aloha"), OK);  // miznu po reallokacii teda po zavolani
    EXPECT_EQ(hash_map_contains(map, "test"), OK);   // reserve
    EXPECT_EQ(hash_map_contains(map, "hindi"), OK);

    ASSERT_EQ(hash_map_capacity(map), 16);
    EXPECT_EQ(hash_map_reserve(map, 16), OK);  // ocakavam ze value je znovu 16

    ASSERT_EQ(hash_map_size(map), 3);  // po pridani 3 prvkov musi mat size = 3

    EXPECT_EQ(hash_map_reserve(map, 2), VALUE_ERROR);     // false, mame 3 polozky size !< mems
    EXPECT_EQ(hash_map_reserve(map, -15), MEMORY_ERROR);  // false, nemozme allokovat zaporne hodnoty
    ASSERT_EQ(hash_map_capacity(map), 16);                // hodnota ostava nezmenena

    EXPECT_EQ(hash_map_reserve(map, 9999999999999999), MEMORY_ERROR);  // false, prilis velka hodnota pre allokaciu
    ASSERT_EQ(hash_map_capacity(map), 16);                             // hodnota ostava nezmenena
}

TEST_F(NonEmptyMap, Capacity) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne

    EXPECT_EQ(hash_map_capacity(map), 8);

    hash_map_reserve(map, 16);
    EXPECT_EQ(hash_map_capacity(map), 16);

    hash_map_put(map, "aloha", 5);  // pridavame prvok
    hash_map_put(map, "test", 12);  // pridavame prvok
    hash_map_put(map, "car", 22);   // pridavame prvok

    EXPECT_EQ(hash_map_capacity(map), 16);  // po pridani prvkov sa meni size nie capacity
}

TEST_F(NonEmptyMap, Contains) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne

    EXPECT_FALSE(hash_map_contains(map, "aloha"));  // teda prazdna mapa by nemala obsahovat ziaden kluc

    hash_map_put(map, "aloha", 5);  // pridavame prvok
    hash_map_put(map, "test", 12);  // pridavame prvok

    EXPECT_TRUE(hash_map_contains(map, "aloha"));  // testujeme 2 vlozene prvky a jeden neexistujuci
    EXPECT_TRUE(hash_map_contains(map, "test"));
    EXPECT_FALSE(hash_map_contains(map, "boom"));  // pvok neexistuje
}

TEST_F(NonEmptyMap, Put) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne
    ASSERT_EQ(hash_map_size(map), 0);
    size_t starting_capacity = hash_map_capacity(map);
    EXPECT_EQ(starting_capacity, 8);

    EXPECT_EQ(hash_map_put(map, "hola", 6), OK);  // true mapa je prazdna vkladame platny kluc s value
    EXPECT_EQ(hash_map_size(map), 1);             // kontrola size po vlozeni

    hash_map_clear(map);
    ASSERT_EQ(hash_map_size(map), 0);

    EXPECT_EQ(hash_map_put(map, "hola", 6), OK);
    EXPECT_EQ(hash_map_put(map, "lala", 7), OK);
    EXPECT_EQ(hash_map_put(map, "hola", 44), KEY_ALREADY_EXISTS);
    EXPECT_EQ(hash_map_put(map, "jjks", 32), OK);
    EXPECT_EQ(hash_map_put(map, "jojo", 22), OK);
    EXPECT_EQ(hash_map_put(map, "haha", 34), OK);
    EXPECT_EQ(hash_map_put(map, "kila", 2), OK);
    ASSERT_EQ(hash_map_size(map), 6);

    // malo by nastat pri 6 prvkoch
    // (2/3)*8 ~ 5.3
    // overime reallokaciu
    EXPECT_GT(hash_map_capacity(map), starting_capacity);  // kontrola ci sa kapaicta naozaj zvacsila orpoti povodnej
}

TEST_F(NonEmptyMap, Pop) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne

    int value;
    ASSERT_EQ(hash_map_pop(map, "glass", &value), KEY_ERROR);  // mapa je prazdna teda funkcia by mala vratit KEY_ERROR
    EXPECT_EQ(hash_map_size(map), 0);

    EXPECT_EQ(hash_map_put(map, "glass", 2), OK);  // pridali sme prvok "glass", ocakavame ze po pridani sme
    EXPECT_EQ(hash_map_size(map), 1);
    ASSERT_EQ(hash_map_pop(map, "glass", &value), OK);  // schopni ho odobrat

    ASSERT_FALSE(hash_map_contains(map, "glass"));
}

TEST_F(NonEmptyMap, Get) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne

    int value;
    EXPECT_EQ(hash_map_size(map), 0);
    EXPECT_EQ(hash_map_get(map, "ahaha", &value), KEY_ERROR);
    ASSERT_EQ(hash_map_size(map), 0);

    EXPECT_EQ(hash_map_put(map, "storm", 90), OK);
    EXPECT_EQ(hash_map_get(map, "storm", &value), OK);
    ASSERT_EQ(hash_map_size(map), 1);
}

TEST_F(NonEmptyMap, Remove) {
    ASSERT_TRUE(map != NULL);  // overenie ze alokacia prebehla uspesne
    ASSERT_EQ(hash_map_size(map), 0);

    EXPECT_EQ(hash_map_remove(map, "sound"), KEY_ERROR);

    EXPECT_EQ(hash_map_put(map, "melon", 2), OK);
    EXPECT_EQ(hash_map_size(map), 1);
    EXPECT_EQ(hash_map_remove(map, "melon"), OK);

    ASSERT_FALSE(hash_map_contains(map, "melon"));
}

/*** Konec souboru white_box_tests.cpp ***/