//======= Copyright (c) 2025, FIT VUT Brno, All rights reserved. ============//
//
// Purpose:     Red-Black Tree - public interface tests
//
// $NoKeywords: $ivs_project_1 $black_box_tests.cpp
// $Author:     Andrej Bliznak <xblizna00@stud.fit.vutbr.cz>
// $Date:       $2025-02-19
//============================================================================//
/**
 * @file black_box_tests.cpp
 * @author Andrej Bliznak
 *
 * @brief Implementace testu binarniho stromu.
 */

#include <vector>

#include "gtest/gtest.h"
#include "red_black_tree.h"

//============================================================================//
// ** ZDE DOPLNTE TESTY **
//
// Zde doplnte testy Red-Black Tree, testujte nasledujici:
// 1. Verejne rozhrani stromu
//    - InsertNode/DeleteNode a FindNode
//    - Chovani techto metod testuje pro prazdny i neprazdny strom.
// 2. Axiomy (tedy vzdy platne vlastnosti) Red-Black Tree:
//    - Vsechny listove uzly stromu jsou *VZDY* cerne.
//    - Kazdy cerveny uzel muze mit *POUZE* cerne potomky.
//    - Vsechny cesty od kazdeho listoveho uzlu ke koreni stromu obsahuji
//      *STEJNY* pocet cernych uzlu.
//============================================================================//

class EmptyTree : public ::testing::Test {
   protected:
    BinaryTree tree;

    virtual void SetUp() {
    }
    virtual void TearDown() {
    }
};

class NonEmptyTree : public ::testing::Test {
   protected:
    BinaryTree tree;

    virtual void SetUp() {
    }
    virtual void TearDown() {
    }
};

class TreeAxioms : public ::testing::Test {
   protected:
    BinaryTree tree;

    virtual void SetUp() {
    }
    virtual void TearDown() {
    }
};

/*
********************TESTY ZAKLADNYCH FUNKCII************************
*/
TEST_F(EmptyTree, InsertNode) {
    ASSERT_TRUE(tree.GetRoot() == NULL);

    EXPECT_TRUE(tree.InsertNode(10).first);        // ocakavam true lebo strom bol prazdny
    EXPECT_TRUE(tree.InsertNode(-9999999).first);  // pocitam so zapornou hodnotou
    EXPECT_FALSE(tree.InsertNode(10).first);       // ocakavam false kvoli duplicite

    EXPECT_TRUE(tree.InsertNode(0).first);        // krajna hodnota
    EXPECT_TRUE(tree.InsertNode(-1).first);       // zaporna hodnota
    EXPECT_TRUE(tree.InsertNode(5978424).first);  // velke cislo
}

TEST_F(EmptyTree, FindNode) {
    ASSERT_TRUE(tree.GetRoot() == NULL);

    EXPECT_TRUE(tree.FindNode(42) == NULL);  // ocakavam false lebo strom je prazdny
    EXPECT_TRUE(tree.FindNode(10) == NULL);
}
TEST_F(EmptyTree, DeleteNode) {
    ASSERT_TRUE(tree.GetRoot() == NULL);

    EXPECT_FALSE(tree.DeleteNode(15));  // ocakavam false lebo strom je prazdny
    EXPECT_FALSE(tree.DeleteNode(10));  //-//-
}

TEST_F(NonEmptyTree, InsertNode) {

    EXPECT_TRUE(tree.InsertNode(10).first);   // ocakavam true ak sa tam hodnota nenachdza
    EXPECT_TRUE(tree.InsertNode(50).first);   // po vytvoreni new stromu vnom logicky niesu stare casti
    EXPECT_FALSE(tree.InsertNode(50).first);  // false, ocakvam ze 50 uz v strome je
    EXPECT_FALSE(tree.InsertNode(10).first);  // 10 sme uz pridali, teda jednalo by sa o duplicitu

    EXPECT_TRUE(tree.InsertNode(0).first);        // krajna hodnota
    EXPECT_TRUE(tree.InsertNode(-1).first);       // zaporna hodnota
    EXPECT_TRUE(tree.InsertNode(7897789).first);  // velke cislo
}
TEST_F(NonEmptyTree, FindNode) {

    tree.InsertNode(10);
    tree.InsertNode(50);                     // vlozenie 10 a 50
    EXPECT_TRUE(tree.FindNode(50) != NULL);  // ocakavam ze 50 uz v strome je
    EXPECT_TRUE(tree.FindNode(36) == NULL);  // false, 36 nie je v strome
}
TEST_F(NonEmptyTree, DeleteNode) {

    tree.InsertNode(10);
    tree.InsertNode(50);                // pridanie 10 a 50
    ASSERT_TRUE(tree.DeleteNode(10));   // mozme deletnut 10 kedze uz v strome je
    EXPECT_FALSE(tree.DeleteNode(31));  // nemozme vymazat nieco co sa tam nenachadza
}
/*
********************TESTY AXIOMOV DOWN***********************
*/

TEST_F(TreeAxioms, Axiom1) {
    tree.InsertNode(10);
    tree.InsertNode(20);
    tree.InsertNode(30);

    std::vector<BinaryTree::Node_t *> leafNodes;
    tree.GetLeafNodes(leafNodes);

    ASSERT_FALSE(leafNodes.empty());  // kontrola ci sme ziskali nejake listy

    for (unsigned i = 0; i < leafNodes.size(); i++) {  // kontrola velkosti teda definicia ukoncenia
        EXPECT_EQ(leafNodes[i]->color, BLACK);         // pre kazdy leaf ocakavame ze je cierny (leaf bez potomkov)
    }  // teda porovnavame farbu noudu s BLACK rgb
}
TEST_F(TreeAxioms, Axiom2) {
    tree.InsertNode(10);
    tree.InsertNode(20);
    tree.InsertNode(30);

    std::vector<BinaryTree::Node_t *> globalNodes;
    tree.GetAllNodes(globalNodes);

    ASSERT_FALSE(globalNodes.empty());  // kontrola ci strom nie je prazdny

    for (unsigned i = 0; i < globalNodes.size(); i++) {
        if (globalNodes[i]->color == RED) {  // za predpokladu ze cerveny uzol ma dvoch potomkov
            if (globalNodes[i]->pLeft != NULL) {
                ASSERT_EQ(globalNodes[i]->pLeft->color, BLACK);
            }
            if (globalNodes[i]->pRight != NULL) {
                ASSERT_EQ(globalNodes[i]->pRight->color, BLACK);
            }
        }
    }
}
TEST_F(TreeAxioms, Axiom3) {
    tree.InsertNode(10);
    tree.InsertNode(20);
    tree.InsertNode(30);

    std::vector<BinaryTree::Node_t *> leafNodes;
    tree.GetLeafNodes(leafNodes);

    ASSERT_FALSE(leafNodes.empty());

    unsigned *NodeToRootSize = new unsigned[leafNodes.size()];  // vektor pre ukladanie dlzok od jednotlivych uzlov

    for (unsigned i = 0; i < leafNodes.size(); i++) {
        unsigned counter = 0;
        BinaryTree::Node_t *current = leafNodes[i];

        while (current->pParent != NULL) {
            if (current->pParent->color == BLACK) {
                counter++;
            }
            current = current->pParent;
        }
        NodeToRootSize[i] = counter;
    }
    for (unsigned k = 1; k < leafNodes.size(); k++) {  // kvoli tomu ze nepotrebujem porovnavat 0 s 0
        ASSERT_EQ(NodeToRootSize[0], NodeToRootSize[k]);
    }
    delete NodeToRootSize;
}

/*** Konec souboru black_box_tests.cpp ***/