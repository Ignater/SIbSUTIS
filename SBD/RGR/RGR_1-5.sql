CREATE OR REPLACE PACKAGE PipelineOperations AS
    PROCEDURE UpdatePipelineCompany(
        p_PipelineID IN NUMBER, 
        p_PipelineName IN VARCHAR2, 
        p_CompanyID IN NUMBER, 
        p_CompanyName IN VARCHAR2
    );
    FUNCTION GetMaxCompanyPipeline RETURN GasPipelines%ROWTYPE;
    PROCEDURE DisplayMaxCompanyPipeline;
END PipelineOperations;
/

CREATE OR REPLACE PACKAGE BODY PipelineOperations AS
    PROCEDURE UpdatePipelineCompany(
        p_PipelineID IN NUMBER, 
        p_PipelineName IN VARCHAR2, 
        p_CompanyID IN NUMBER, 
        p_CompanyName IN VARCHAR2
    ) IS
    BEGIN
        -- Добавляем новый газопровод, если он ещё не существует
        MERGE INTO GasPipelines gp
        USING dual
        ON (gp.PipelineID = p_PipelineID)
        WHEN NOT MATCHED THEN
            INSERT (PipelineID, PipelineName)
            VALUES (p_PipelineID, p_PipelineName);

        -- Добавляем новую компанию, если она ещё не существует
        MERGE INTO ConstructionCompanies cc
        USING dual
        ON (cc.CompanyID = p_CompanyID)
        WHEN NOT MATCHED THEN
            INSERT (CompanyID, CompanyName, PipelineID)
            VALUES (p_CompanyID, p_CompanyName, p_PipelineID);

        COMMIT;
    EXCEPTION
        WHEN OTHERS THEN
            ROLLBACK;
            RAISE;
    END UpdatePipelineCompany;

    FUNCTION GetMaxCompanyPipeline RETURN GasPipelines%ROWTYPE IS
        v_Result GasPipelines%ROWTYPE;
    BEGIN
        -- Находим газопровод с максимальным количеством компаний
        SELECT gp.* INTO v_Result
        FROM GasPipelines gp
        WHERE gp.PipelineID = (
            SELECT PipelineID
            FROM (
                SELECT PipelineID, COUNT(*) AS cnt
                FROM ConstructionCompanies
                GROUP BY PipelineID
                ORDER BY cnt DESC
            )
            WHERE ROWNUM = 1
        );
        RETURN v_Result;
    END GetMaxCompanyPipeline;

    PROCEDURE DisplayMaxCompanyPipeline IS
        v_Pipeline GasPipelines%ROWTYPE;
    BEGIN
        -- Получаем газопровод с максимальным количеством компаний
        v_Pipeline := GetMaxCompanyPipeline;
        
        -- Выводим информацию
        DBMS_OUTPUT.PUT_LINE('Pipeline ID: ' || v_Pipeline.PipelineID || ', Name: ' || v_Pipeline.PipelineName);
    END DisplayMaxCompanyPipeline;
END PipelineOperations;
/
GRANT SELECT ON PipelineCompanyView TO PUBLIC;
GRANT EXECUTE ON PipelineOperations TO WKSP_SBDTRIFONOVIP112;
SELECT * FROM ALL_TAB_PRIVS WHERE TABLE_NAME='PIPELINEOPERATIONS';
