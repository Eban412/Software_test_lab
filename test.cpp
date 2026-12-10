#include "pch.h"
#include <vector>
#include <climits>
#include <cstdint>

/* stub functie log (compatibil cu extern void log(int valoare) din codul initial) */
static std::vector<int> g_log_calls;

#define log log_stub                 // inlocuire log() extern cu stub-ul creat pentru verificarea apelurilor
extern "C" {
#include "nivel_10_initial.c"
}
#undef log

void log_stub(int valoare)         // implementarea stub-ului
{
    g_log_calls.push_back(valoare);
}

/* Clasa care reseteaza stub-ul dupa fiecare test */
class Nivel10InitialTest : public ::testing::Test
{
protected:
    void SetUp() override { g_log_calls.clear(); }
};

/* driver 1 nivel_10_element  (R06, R07, R14) */
TEST_F(Nivel10InitialTest, Element_PesteaPrag_LimitatLaPrag)            // clasa de echivalenta >80
{
    EXPECT_EQ(80, nivel_10_element(100, 80));
}

TEST_F(Nivel10InitialTest, Element_Boundary_EgalCuPrag)                 // limita 80
{
    EXPECT_EQ(80, nivel_10_element(80, 80));
}

TEST_F(Nivel10InitialTest, Element_Boundary_SubPrag)                    // limita 79
{
    EXPECT_EQ(79, nivel_10_element(79, 80));
}

TEST_F(Nivel10InitialTest, Element_Boundary_PestepragCuUnu)             // limita 81
{
    EXPECT_EQ(80, nivel_10_element(81, 80));
}

TEST_F(Nivel10InitialTest, Element_Zero_Neschimbat)                     // limita 0
{
    EXPECT_EQ(0, nivel_10_element(0, 80));
}

TEST_F(Nivel10InitialTest, Element_Negativ_DevineZero)                  // R14, limita -1
{
    EXPECT_EQ(0, nivel_10_element(-1, 80));
}

TEST_F(Nivel10InitialTest, Element_IntMin_DevineZero)                   // error guessing
{
    EXPECT_EQ(0, nivel_10_element(INT_MIN, 80));
}

TEST_F(Nivel10InitialTest, Element_AmbeleDecizii_True)                  // decision: valoare>prag SI valoare<0
{
    EXPECT_EQ(0, nivel_10_element(-5, -10));
}

/* driver 2 nivel_10_agregat  (R05, R06, R08, R09) */
TEST_F(Nivel10InitialTest, Agregat_NZero_ReturneazaZero)                // R08, while fals de la inceput
{
    int d[1] = { 99 };
    EXPECT_EQ(0, nivel_10_agregat(d, 0, 80));
}

TEST_F(Nivel10InitialTest, Agregat_UnElement)                           // boundary n=1
{
    int d[1] = { 7 };
    EXPECT_EQ(7, nivel_10_agregat(d, 1, 80));
}

TEST_F(Nivel10InitialTest, Agregat_SumaCorecta_ToateElementele)         // R05, R09
{
    int d[4] = { 1, 2, 3, 4 };
    EXPECT_EQ(10, nivel_10_agregat(d, 4, 80));
}

TEST_F(Nivel10InitialTest, Agregat_FolosesteElementul_Limitare_Negativ)  // R06, R07, R14: 80 + 0 + 50
{
    int d[3] = { 100, -5, 50 };
    EXPECT_EQ(130, nivel_10_agregat(d, 3, 80));
}

TEST_F(Nivel10InitialTest, Agregat_NuCitesteDupaN)                      // R05: indicii 0..n-1
{
    int d[4] = { 1, 2, 3, 1000 };
    EXPECT_EQ(6, nivel_10_agregat(d, 3, 80));
}

/* driver 3 nivel_10_proces (functia publica) */
/* teste negative */
TEST_F(Nivel10InitialTest, Proces_NNegativ_Minus1_LogApelatOData)       // R02, R13, R17 (asteapta log(-1))
{
    EXPECT_EQ(-1, nivel_10_proces(nullptr, -1));
    ASSERT_EQ(1u, g_log_calls.size());
    EXPECT_EQ(-1, g_log_calls[0]);
}

TEST_F(Nivel10InitialTest, Proces_NIntMin_Minus1_UnSingurLog)           // boundary extrem (asteapta log(-1))
{
    EXPECT_EQ(-1, nivel_10_proces(nullptr, INT_MIN));
    ASSERT_EQ(1u, g_log_calls.size());
    EXPECT_EQ(-1, g_log_calls[0]);
}

TEST_F(Nivel10InitialTest, Proces_NZero_Minus3_LogZero)                 // R03, R16 (asteapta -3 si un log(0))
{
    int d[1] = { 5 };
    EXPECT_EQ(-3, nivel_10_proces(d, 0));
    ASSERT_EQ(1u, g_log_calls.size());
    EXPECT_EQ(0, g_log_calls[0]);
}

TEST_F(Nivel10InitialTest, Proces_NZero_DateNull_TotMinus3)             // ordinea verificarilor (asteapta -3)
{
    EXPECT_EQ(-3, nivel_10_proces(nullptr, 0));
    ASSERT_EQ(1u, g_log_calls.size());
    EXPECT_EQ(0, g_log_calls[0]);
}

TEST_F(Nivel10InitialTest, Proces_DateNull_NUnu_Minus2_FaraLog)         // R04, boundary n=1
{
    EXPECT_EQ(-2, nivel_10_proces(nullptr, 1));
    EXPECT_TRUE(g_log_calls.empty());
}

TEST_F(Nivel10InitialTest, Proces_DateNull_NMare_Minus2)                // R04, clasa n>1
{
    EXPECT_EQ(-2, nivel_10_proces(nullptr, 3));
    EXPECT_TRUE(g_log_calls.empty());
}

/* teste pozitive */
TEST_F(Nivel10InitialTest, Proces_UnElement_ReturneazaElementul)        // boundary n=1 -> impartire la zero in codul initial
{
    int d[1] = { 50 };
    EXPECT_EQ(50, nivel_10_proces(d, 1));
    ASSERT_EQ(1u, g_log_calls.size());
    EXPECT_EQ(50, g_log_calls[0]);
}

TEST_F(Nivel10InitialTest, Proces_Media_10_20_30)                       // R10, R12 (asteapta media 20)
{
    int d[3] = { 10, 20, 30 };
    EXPECT_EQ(20, nivel_10_proces(d, 3));
    ASSERT_EQ(1u, g_log_calls.size());
    EXPECT_EQ(20, g_log_calls[0]);
}

TEST_F(Nivel10InitialTest, Proces_ValoriPesteLimita_RezultatMax80)      // R07, R11 prin limitarea elementelor
{
    int d[2] = { 100, 200 };
    EXPECT_EQ(80, nivel_10_proces(d, 2));
    ASSERT_FALSE(g_log_calls.empty());
    EXPECT_EQ(80, g_log_calls.back());
}

TEST_F(Nivel10InitialTest, Proces_ToateEgaleCuPrag_80)                  // boundary 80
{
    int d[3] = { 80, 80, 80 };
    EXPECT_EQ(80, nivel_10_proces(d, 3));
}

TEST_F(Nivel10InitialTest, Proces_ElementeNegative_TratateCaZero)       // R14: (0+20)/2
{
    int d[2] = { -10, 20 };
    EXPECT_EQ(10, nivel_10_proces(d, 2));
}

TEST_F(Nivel10InitialTest, Proces_ImpartireIntreaga_Trunchiere)         // clasa: rest != 0
{
    int d[2] = { 1, 2 };
    EXPECT_EQ(1, nivel_10_proces(d, 2));
}

TEST_F(Nivel10InitialTest, Proces_ToateZero)                            // boundary 0
{
    int d[3] = { 0, 0, 0 };
    EXPECT_EQ(0, nivel_10_proces(d, 3));
    ASSERT_FALSE(g_log_calls.empty());
    EXPECT_EQ(0, g_log_calls.back());
}
