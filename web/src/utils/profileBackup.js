export function sanitizeProfilesForBackup(profiles) {
  return (profiles || []).map(profile => {
    const sanitized = { ...profile };
    delete sanitized.id;
    delete sanitized.selected;
    delete sanitized.favorite;
    return sanitized;
  });
}

export function buildProfilesBackupFilename(date = new Date()) {
  return `profiles-backup-${date.getTime()}.json`;
}
