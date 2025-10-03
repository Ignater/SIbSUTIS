CREATE OR REPLACE TRIGGER CheckPipelineName
BEFORE INSERT OR UPDATE ON GasPipelines
FOR EACH ROW
BEGIN
    IF :NEW.PipelineName IS NULL THEN
        RAISE_APPLICATION_ERROR(-20001, 'Pipeline name cannot be null');
    END IF;
END;
/