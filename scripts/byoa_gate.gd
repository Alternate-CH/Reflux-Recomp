class_name ByoaGate
extends RefCounted

const ANDROID_CANDIDATES := [
	"/storage/emulated/0/Android/data/com.refluxrecomp.byoa/files/extracted",
	"/sdcard/Android/data/com.refluxrecomp.byoa/files/extracted",
]

static func _has_manifest(dir_path: String) -> bool:
	var manifest := dir_path.path_join("manifest.json")
	if FileAccess.file_exists(manifest):
		return true
	var f := FileAccess.open(manifest, FileAccess.READ)
	if f != null:
		f.close()
		return true
	return false

static func resolve_extracted_dir() -> String:
	if OS.get_name() == "Android":
		for candidate in ANDROID_CANDIDATES:
			if _has_manifest(candidate):
				return candidate
		var user_extracted := OS.get_user_data_dir().path_join("extracted")
		if _has_manifest(user_extracted):
			return user_extracted
		return ANDROID_CANDIDATES[0]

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

	if not _has_manifest(root):
		return {
			"ok": false,
			"root": root,
			"error": "Missing manifest.json at:\n%s\n\nRun the PC BYOA extractor first." % root.path_join("manifest.json")
		}

	return {"ok": true, "root": root, "error": ""}
