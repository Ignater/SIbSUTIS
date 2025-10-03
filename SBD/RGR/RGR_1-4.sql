CREATE OR REPLACE VIEW PipelineCompanyView AS
SELECT gp.PipelineID, gp.PipelineName, cc.CompanyID, cc.CompanyName
FROM GasPipelines gp
JOIN ConstructionCompanies cc ON gp.PipelineID = cc.PipelineID;
GRANT SELECT ON PipelineCompanyView TO PUBLIC;
SELECT * FROM PipelineCompanyView;
SELECT * FROM ALL_TAB_PRIVS;