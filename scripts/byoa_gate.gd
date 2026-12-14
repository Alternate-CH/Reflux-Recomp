class_name ByoaGate
extends RefCounted

const ANDROID_EXTERNAL_PATH := "/sdcard/Android/data/com.refluxrecomp.byoa/files/extracted"

static func resolve_extracted_dir() -> String:
	if OS.get_name() == "Android":
		if DirAccess.dir_exists_absolute(ANDROID_EXTERNAL_PATH):
			return ANDROID_EXTERNAL_PATH
		return OS.get_user_data_dir().path_join("extracted")
	# Desktop: check ./extracted next to executable or project, then user://extracted
	var local_dir := OS.get_executable_path().get_base_dir().path_join("extracted")
	if DirAccess.dir_exists_absolute(local_dir):
		return local_dir
	var proj_dir := ProjectSettings.globalize_path("res://extracted")
	if DirAccess.dir_exists_absolute(proj_dir):
		return proj_dir
	return OS.get_user_data_dir().path_join("extracted")

static func verify() -> Dictionary:
	var root := resolve_extracted_dir()
	if not DirAccess.dir_exists_absolute(root):
		return {
			"ok": false,
			"root": root,
			"error": "BYOA assets not found at:\n%s\n\nPush manifest.json and your extracted assets there to launch." % root
		}

	var manifest := root.path_join("manifest.json")
	if not FileAccess.file_exists(manifest):
		return {
			"ok": false,
			"root": root,
			"error": "Missing manifest.json at:\n%s\n\nRun the PC BYOA extractor first." % manifest
		}

	return {"ok": true, "root": root, "error": ""}
