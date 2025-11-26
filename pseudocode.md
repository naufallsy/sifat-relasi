// Pseudocode Main Program
```
PROGRAM SifatRelasi
    CALL LoopProgram()
END PROGRAM
```

// Pseudocode Loop Program
```
PROCEDURE LoopProgram()
    DECLARE ulang :  CHAR
    DO
        DECLARE jumlahHimpunan : int
        WRITE "Masukkan jumlah himpunan yang ingin diuji: "
        READ jumlahHimpunan

        FOR i ← 1 TO jumlahHimpunan DO
            WRITE "=== HIMPUNAN KE-", i, "==="
            CALL ProsesHimpunan()
        END FOR

        WRITE "Apakah ingin mengulang program? (y/n): "
        READ ulang
    WHILE ulang = 'y' OR ulang = 'Y'

    WRITE "Program selesai. Terima kasih!"
END PROCEDURE
```

// Pseudocode Proses Himpunan
```
PROCEDURE ProsesHimpunan()
    DECLARE n : INT
    WRITE "Masukkan banyak elemen himpunan: "
    READ n

    DECLARE himpunan : ARRAY [1..MAX] OF INT
    FOR i ← 1 TO n DO
        WRITE "Elemen ke-", i, ": "
        READ himpunan[i]
    END FOR

    DECLARE pilih : CHAR
    WRITE "Apakah ingin membuat pasangan terurut otomatis lengkap? (y/n): "
    READ pilih

    DECLARE pasanganA : ARRAY [1..MAX*MAX] OF INT
    DECLARE pasanganB : ARRAY [1..MAX*MAX] OF INT
    DECLARE jumlah : INT ← 0


    IF pilih = 'y' OR pilih = 'Y' THEN
        WRITE "=== PASANGAN TERURUT OTOMATIS (LENGKAP) ==="
        FOR i ← 1 TO n DO
            FOR j ← 1 TO n DO
                pasanganA[jumlah] ← himpunan[i]
                pasanganB[jumlah] ← himpunan[j]
                jumlah ← jumlah + 1
                WRITE "(", himpunan[i], ",", himpunan[j], ") "
            END FOR
        END FOR
    ELSE
        WRITE "Masukkan jumlah pasangan terurut : "
        READ jumlah
        FOR i ← 1 TO jumlah DO
            WRITE "Pasangan ke-", i, " (format: a b): "
            READ pasanganA[i], pasanganB[i]
        END FOR
    END IF

    CALL CekRefleksif(himpunan, n, pasanganA, pasanganB, jumlah)
    CALL CekSimetris(pasanganA, pasanganB, jumlah)
    CALL CekTransitif(pasanganA, pasanganB, jumlah)
END PROCEDURE
```
// Pseudocode Cek Refleksif
```
PROCEDURE CekRefleksif(himpunan[], n, pasanganA[], pasanganB[], jumlah)
    DECLARE refleksif : BOOL ← TRUE
    DECLARE irrefleksif : BOOL ← TRUE

    FOR i ← 1 TO n DO
        DECLARE ada : BOOL ← FALSE
        FOR j ← 1 TO jumlah DO
            IF himpunan[i] = pasanganA[j] AND himpunan[i] = pasanganB[j] THEN
                ada ← TRUE
            END IF
        END FOR

        IF ada = TRUE THEN
            irrefleksif ← FALSE
        ELSE
            refleksif ← FALSE
        END IF
    END FOR

    IF refleksif = TRUE THEN
        WRITE "Relasi bersifat REFLEKSIF (semua (a,a) ada)"
    ELSE IF irrefleksif = TRUE THEN
        WRITE "Relasi bersifat IRREFLEKSIF (tidak ada (a,a))"
    ELSE
        WRITE "Relasi bersifat TIDAK REFLEKSIF (hanya sebagian (a,a) ada)"
    END IF
END PROCEDURE
```
// Pseudocode Cek Simetris
```
PROCEDURE cekSimetris(pasanganA : ARRAY OF INTEGER, pasanganB : ARRAY OF INTEGER, jumlah : INTEGER)
    DECLARE simetris : BOOLEAN ← TRUE
    DECLARE asimetris : BOOLEAN ← TRUE
    DECLARE antisimetris : BOOLEAN ← FALSE
    DECLARE tidakAntisimetris : BOOLEAN ← FALSE

    FOR i ← 1 TO jumlah DO
        DECLARE adaBalikan : BOOLEAN ← FALSE

        FOR j ← 1 TO jumlah DO
            IF pasanganA[i] = pasanganB[j] AND pasanganB[i] = pasanganA[j] THEN
                adaBalikan ← TRUE

                IF pasanganA[i] = pasanganB[i] THEN
                    antisimetris ← TRUE
                ELSE
                    tidakAntisimetris ← TRUE
                ENDIF
            ENDIF
        ENDFOR

        IF adaBalikan = FALSE THEN
            simetris ← FALSE
        ENDIF

        IF adaBalikan = TRUE OR pasanganA[i] = pasanganB[i] THEN
            asimetris ← FALSE
        ENDIF
    ENDFOR

    PRINT "=== HASIL SIMETRIS ==="

    IF simetris = TRUE THEN
        PRINT "Relasi bersifat SIMETRIS (setiap (a,b) memiliki pasangan balik (b,a))"
    ELSE IF asimetris = TRUE THEN
        PRINT "Relasi bersifat ASIMETRIS (tidak ada (a,b) dan (b,a))"
    ELSE IF antisimetris = TRUE AND tidakAntisimetris = FALSE THEN
        PRINT "Relasi bersifat ANTISIMETRIS (terdapat pasangan (a,b) dan (b,a) dengan a = b)"
    ELSE IF tidakAntisimetris = TRUE THEN
        PRINT "Relasi TIDAK ANTISIMETRIS (terdapat pasangan (a,b) dan (b,a) dengan a ≠ b)"
    ELSE
        PRINT "Relasi tidak memiliki sifat simetri tertentu"
    ENDIF
END PROCEDURE
```
// Pseudocode Cek Transitif
```
PROCEDURE cekTransitif(pasanganA : ARRAY OF INTEGER, pasanganB : ARRAY OF INTEGER, jumlah : INTEGER)
    DECLARE transitif : BOOLEAN ← TRUE

    FOR i ← 1 TO jumlah DO
        FOR j ← 1 TO jumlah DO
            IF pasanganB[i] = pasanganA[j] THEN
                DECLARE ada : BOOLEAN ← FALSE

                FOR k ← 1 TO jumlah DO
                    IF pasanganA[k] = pasanganA[i] AND pasanganB[k] = pasanganB[j] THEN
                        ada ← TRUE
                        BREAK
                    ENDIF
                ENDFOR

                IF ada = FALSE THEN
                    transitif ← FALSE
                ENDIF
            ENDIF
        ENDFOR
    ENDFOR

    PRINT "=== HASIL TRANSITIF ==="
    IF transitif = TRUE THEN
        PRINT "Relasi bersifat TRANSITIF"
    ELSE
        PRINT "Relasi bersifat TIDAK TRANSITIF"
    ENDIF
END PROCEDURE
```