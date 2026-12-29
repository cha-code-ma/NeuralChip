import csv, random

random.seed(42)

def normalize(x, lo, hi):
    return (x - lo) / (hi - lo)

with open("sollicitaties.csv", "w", newline="") as f:
    w = csv.writer(f)
    w.writerow(["ervaring", "opleiding", "score_test",
                "communicatie", "beschikbaarheid", "aangenomen"])

    for _ in range(400):
        ervaring        = random.randint(0, 15)
        opleiding       = random.randint(0, 5)
        score_test      = random.randint(0, 100)
        communicatie    = random.randint(0, 10)
        beschikbaarheid = random.randint(0, 40)

        # realistische score met afnemend effect en drempels
        erv_eff = min(ervaring, 5) * 2.0 + max(0, ervaring - 5) * 0.5
        opl_eff = opleiding * 3.0 if opleiding >= 2 else 0.0
        test_eff = score_test * 0.5
        comm_eff = communicatie * 4.0
        besch_eff = beschikbaarheid * 0.2

        punten = erv_eff + opl_eff + test_eff + comm_eff + besch_eff

        # harde afwijzing bij te weinig beschikbaarheid
        if beschikbaarheid < 16:
            aangenomen = 0
        else:
            # drempel + kleine ruis
            aangenomen = 1 if punten + random.uniform(-3, 3) >= 55 else 0

        w.writerow([
            round(normalize(ervaring, 0, 15), 4),
            round(normalize(opleiding, 0, 5), 4),
            round(normalize(score_test, 0, 100), 4),
            round(normalize(communicatie, 0, 10), 4),
            round(normalize(beschikbaarheid, 0, 40), 4),
            aangenomen
        ])

print("sollicitaties.csv geschreven (400 rijen, genormaliseerd)")