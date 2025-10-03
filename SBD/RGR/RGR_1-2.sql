CREATE OR REPLACE PACKAGE TableManagement AS
    PROCEDURE PopulateTables;
    PROCEDURE ClearTables;
END TableManagement;
/

CREATE OR REPLACE PACKAGE BODY TableManagement AS
    PROCEDURE PopulateTables IS
    BEGIN
        -- Очистка таблиц перед заполнением
        DELETE FROM ConstructionCompanies;
        DELETE FROM GasPipelines;

        -- Заполнение таблицы GasPipelines
        INSERT INTO GasPipelines (PipelineID, PipelineName) VALUES (1, 'Ямал-Европа');
        INSERT INTO GasPipelines (PipelineID, PipelineName) VALUES (2, 'Уренгой-Помары-Ужгород');
        INSERT INTO GasPipelines (PipelineID, PipelineName) VALUES (3, 'Бованенково-Ухта');
        INSERT INTO GasPipelines (PipelineID, PipelineName) VALUES (4, 'Сахалин-Хабаровск-Владивосток');
        INSERT INTO GasPipelines (PipelineID, PipelineName) VALUES (5, 'Ухта-Грязовец');

        -- Заполнение таблицы ConstructionCompanies
        INSERT INTO ConstructionCompanies (CompanyID, CompanyName, PipelineID) VALUES (1, 'Промстрой', 2);
        INSERT INTO ConstructionCompanies (CompanyID, CompanyName, PipelineID) VALUES (2, 'Велесстрой', 3);
        INSERT INTO ConstructionCompanies (CompanyID, CompanyName, PipelineID) VALUES (3, 'АВП-Групп', 4);
        INSERT INTO ConstructionCompanies (CompanyID, CompanyName, PipelineID) VALUES (4, 'ЗНГС-Прометей', 1);
        INSERT INTO ConstructionCompanies (CompanyID, CompanyName, PipelineID) VALUES (5, 'ПрофГазСтрой', 3);
        INSERT INTO ConstructionCompanies (CompanyID, CompanyName, PipelineID) VALUES (6, 'БТСвап', 1);
        INSERT INTO ConstructionCompanies (CompanyID, CompanyName, PipelineID) VALUES (7, 'Химсталькон-Инжениринг', 2);
        INSERT INTO ConstructionCompanies (CompanyID, CompanyName, PipelineID) VALUES (8, 'Паркнефть', 1);
        INSERT INTO ConstructionCompanies (CompanyID, CompanyName, PipelineID) VALUES (9, 'МетанСити', 4);
        INSERT INTO ConstructionCompanies (CompanyID, CompanyName, PipelineID) VALUES (10, 'Стройгазмонтаж', 5);


        COMMIT;
    EXCEPTION
        WHEN OTHERS THEN
            ROLLBACK;
            RAISE;
    END PopulateTables;

    PROCEDURE ClearTables IS
    BEGIN
        DELETE FROM ConstructionCompanies;
        DELETE FROM GasPipelines;
        COMMIT;
    EXCEPTION
        WHEN OTHERS THEN
            ROLLBACK;
            RAISE;
    END ClearTables;
END TableManagement;
/