-- Создание таблицы "Газопроводы"
CREATE TABLE GasPipelines (
    PipelineID NUMBER PRIMARY KEY,
    PipelineName VARCHAR2(100) NOT NULL
);

-- Создание таблицы "Строительные компании"
CREATE TABLE ConstructionCompanies (
    CompanyID NUMBER PRIMARY KEY,
    CompanyName VARCHAR2(100) NOT NULL,
    PipelineID NUMBER,
    CONSTRAINT fk_pipeline FOREIGN KEY (PipelineID) REFERENCES GasPipelines(PipelineID)
);