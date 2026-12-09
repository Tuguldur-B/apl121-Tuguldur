# Pseudokod — Uvliin tulsh (Sedev #20)

Blok schem (`quest.fprg`)-iin blok burtei alham alhamaar tohirno.

## Main

```
EHLEH
  ZARLAH dayName[7] <- {"Davaa","Myagmar","Lkhagva","Purev","Baasan","Byamba","Nyam"}
  ZARLAH temp[7], level[7], bags[7], cost[7]
  ZARLAH price, walls, i, maxDay        (buhel)
  ZARLAH coef, baseBags, totalBags, totalCost, monthCost   (bodit)
  totalBags <- 0
  totalCost <- 0
  HEVLEH "=== Uvliin tulsh: 7 honogiin zardal ==="

  // Oroltiin shalgalt (do-while)
  DAVTAH
      HEVLEH "Neg shuudai tulshnii une (1000-20000 tugrug): "
      UNSHIH price
  NUHTSUL UNEN BAIHAD (price < 1000 || price > 20000)

  DAVTAH
      HEVLEH "Geriin haniin too (4, 5, 6, 8): "
      UNSHIH walls
  NUHTSUL UNEN BAIHAD (walls != 4 && walls != 5 && walls != 6 && walls != 8)

  // Geriin hemjeenii koeffitsient (else-if shat)
  HEREV walls == 4 BOL coef <- 0.8
  UGUI BUGUUD walls == 5 BOL coef <- 1.0
  UGUI BUGUUD walls == 6 BOL coef <- 1.2
  UGUI BOL coef <- 1.5

  i = 0-ees 6 hurtel DAVTAH
      DAVTAH
          HEVLEH dayName[i] + " garigiin hem (-50..15 C): "
          UNSHIH temp[i]
      NUHTSUL UNEN BAIHAD (temp[i] < -50 || temp[i] > 15)

      // Hereglee tuvshin (else-if shat)
      HEREV temp[i] >= 0 BOL          level[i] <- "Baga";     baseBags <- 0.5
      UGUI BUGUUD temp[i] >= -10 BOL  level[i] <- "Dund";     baseBags <- 1.0
      UGUI BUGUUD temp[i] >= -20 BOL  level[i] <- "Ikh";      baseBags <- 1.5
      UGUI BUGUUD temp[i] >= -30 BOL  level[i] <- "Mash ikh"; baseBags <- 2.0
      UGUI BOL                         level[i] <- "Ontsgoi";  baseBags <- 2.5

      bags[i]   <- baseBags * coef
      cost[i]   <- bags[i] * price
      totalBags <- totalBags + bags[i]
      totalCost <- totalCost + cost[i]
  DAVTALT DUUSAH

  // Husnegt
  HEVLEH tolgoi "Odor | Hem | Tuvshin | Shuudai | Zardal"
  i = 0-ees 6 hurtel DAVTAH
      HEVLEH dayName[i], temp[i], level[i], bags[i] (2 oron), cost[i] (2 oron)
  DAVTALT DUUSAH

  monthCost <- totalCost / 7 * 30
  HEVLEH totalBags, totalCost, monthCost

  // Hailt — ded algoritm
  maxDay <- FindMaxDay(cost, 7)
  HEVLEH "Hamgiin ikh zartsuulsan odor: " dayName[maxDay], temp[maxDay], cost[maxDay]

  DUUDAH PrintAdvice(totalBags)
DUUSAH
```

## Funkts FindMaxDay(costs[], n) -> buhel

```
idx <- 0
j = 1-ees n-1 hurtel DAVTAH
    HEREV costs[j] > costs[idx] BOL idx <- j
DAVTALT DUUSAH
BUTSAAH idx
```

## Funkts PrintAdvice(totalBags) — utga butsaahgui

```
HEREV totalBags >= 12 BOL        HEVLEH "Zovlomj: Tulsh mash ikh zartsuulj baina. ..."
UGUI BUGUUD totalBags >= 7 BOL   HEVLEH "Zovlomj: Dundaj hereglee. ..."
UGUI BOL                          HEVLEH "Zovlomj: Hereglee baga baina. ..."
```
