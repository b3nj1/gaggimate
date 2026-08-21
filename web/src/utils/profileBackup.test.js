import { test } from 'node:test';
import assert from 'node:assert/strict';
import { sanitizeProfilesForBackup, buildProfilesBackupFilename } from './profileBackup.js';

test('sanitizeProfilesForBackup strips device-local fields', () => {
  const profiles = [
    { id: 1, selected: true, favorite: true, label: 'Ristretto', temperature: 93 },
    { id: 2, selected: false, favorite: false, label: 'Lungo', temperature: 90 },
  ];

  const result = sanitizeProfilesForBackup(profiles);

  assert.deepEqual(result, [
    { label: 'Ristretto', temperature: 93 },
    { label: 'Lungo', temperature: 90 },
  ]);
});

test('sanitizeProfilesForBackup does not mutate the input profiles', () => {
  const profiles = [{ id: 1, selected: true, favorite: true, label: 'Ristretto' }];

  sanitizeProfilesForBackup(profiles);

  assert.deepEqual(profiles[0], { id: 1, selected: true, favorite: true, label: 'Ristretto' });
});

test('sanitizeProfilesForBackup handles missing/empty input', () => {
  assert.deepEqual(sanitizeProfilesForBackup(undefined), []);
  assert.deepEqual(sanitizeProfilesForBackup([]), []);
});

test('buildProfilesBackupFilename includes a timestamp for uniqueness', () => {
  const filename = buildProfilesBackupFilename(new Date(1700000000000));

  assert.equal(filename, 'profiles-backup-1700000000000.json');
});
